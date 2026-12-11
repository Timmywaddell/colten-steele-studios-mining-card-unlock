/* One attended post-RM LINKCFG correction. Default read-only. No NVIDIA PM lock is claimed. */
#define _DEFAULT_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <endian.h>

#define GP "/sys/bus/pci/devices/0000:01:00.0"
#define RP "/sys/bus/pci/devices/0000:00:01.0"
#define BASE "/var/lib/dino-gen2"
#define LATCH "P102_D9_POST_RM_8C040_ATTEMPTED_20261210"
#define PRIOR UINT32_C(0x20585800)
#define TARGET UINT32_C(0x20545800)
#define MASK UINT32_C(0x000c0000)
#define GPU_ID UINT32_C(0x1b0710de)
#define ROOT_ID UINT32_C(0x19018086)
static int gf=-1,rf=-1; static volatile uint32_t *bar;
static unsigned gcap,rcap;
static bool mmio_attempted,retrain_attempted,transition_observed;
static const uint32_t recipe[][3]={{0x8872c,15,6},{0x2241c,0x81,0x81},{0x8841c,0x6000,0},
 {0x8c2c0,4,0},{0x8c300,0x10,0},{0x8c040,MASK,TARGET&MASK},{0x8c1c0,0xf0000,0x20000},{0x88610,0x1001,1}};
static uint64_t now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))_exit(90);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
static bool valid(uint32_t v){return v!=UINT32_MAX&&(v>>16)!=0xbadf;}
static bool width_ok(uint32_t v){return (v&(1u<<29))&&!(v&((1u<<31)|1u));}
/* Exact existing dino_gp102_masked_guard.h logic, using uint32_t operands. */
static int guarded(uint32_t expected,uint32_t observed,uint32_t wanted,uint32_t mask,uint32_t *out){
 if(!out||!mask||expected==UINT32_MAX||observed==UINT32_MAX||wanted==UINT32_MAX)return -22;
 if(expected!=observed)return -11;
 if((wanted&~mask)!=(observed&~mask))return -22;
 *out=(observed&~mask)|(wanted&mask);return 0;
}
static bool ids_alive(void){uint32_t g=0,r=0;return pread(gf,&g,4,0)==4&&pread(rf,&r,4,0)==4&&le32toh(g)==GPU_ID&&le32toh(r)==ROOT_ID;}
static void rollback_before_retrain(void){
 uint32_t observed,next,got;uint16_t gs=0,rs=0;
 if(!ids_alive()){printf("t=%"PRIu64" ROLLBACK_REFUSED identity_unreadable\n",now());return;}
 if(pread(gf,&gs,2,gcap+0x12)!=2||pread(rf,&rs,2,rcap+0x12)!=2||le16toh(gs)!=0x1041||le16toh(rs)!=0x1041){
  printf("t=%"PRIu64" ROLLBACK_REFUSED link_changed_or_unreadable\n",now());return;}
 observed=bar[0x8c040/4];
 if(observed==PRIOR){printf("t=%"PRIu64" ORIGINAL_FIELD_ALREADY_PRESENT\n",now());return;}
 if(!valid(observed)||!width_ok(observed)||guarded(TARGET,observed,PRIOR,MASK,&next)){
  printf("t=%"PRIu64" ROLLBACK_REFUSED observed=%08x\n",now(),observed);return;}
 bar[0x8c040/4]=next; __sync_synchronize(); got=bar[0x8c040/4];
 printf("t=%"PRIu64" PRE_RETRAIN_FIELD_RESTORE got=%08x verified=%d\n",now(),got,got==PRIOR);
}
static void fail(const char *why){
 printf("t=%"PRIu64" FAIL reason=%s errno=%d mmio_attempted=%d retrain_attempted=%d\n",now(),why,errno,mmio_attempted,retrain_attempted);
 if(mmio_attempted&&!retrain_attempted&&!transition_observed)rollback_before_retrain();
 if(retrain_attempted||transition_observed)printf("NO_AUTOMATIC_RETRY_OR_RESTORE_CLAIM_AFTER_LINK_TRANSITION\n");
 exit(retrain_attempted?4:(mmio_attempted?3:2));
}
static void need(bool yes,const char *why){if(!yes)fail(why);}
static uint16_t r16(int fd,off_t off){uint16_t x;need(pread(fd,&x,2,off)==2,"PCI_read16");return le16toh(x);}
static uint32_t r32(int fd,off_t off){uint32_t x;need(pread(fd,&x,4,off)==4,"PCI_read32");return le32toh(x);}
static unsigned cap(int fd){
 uint8_t p=0,h[2];bool seen[256]={false};
 need(r16(fd,6)&0x10,"PCI_capability_list_absent");
 need(pread(fd,&p,1,0x34)==1,"PCI_capability_pointer");p&=0xfc;
 for(unsigned i=0;i<48&&p;i++){
  need(p>=0x40&&p<=0xfc&&!seen[p],"PCI_capability_chain");seen[p]=true;
  need(pread(fd,h,2,p)==2,"PCI_capability_header");if(h[0]==0x10)return p;p=h[1]&0xfc;
 }fail("PCIe_capability_not_found");return 0;
}
static void pci_guards(unsigned gc,unsigned rc){
 need(ids_alive(),"PCI_identity_changed");
 for(int i=0;i<2;i++){
  int fd=i?rf:gf;unsigned c=i?rc:gc;
  uint16_t flags=r16(fd,c+2),tls=r16(fd,c+0x30),sta=r16(fd,c+0x12);
  uint32_t lc=r32(fd,c+0x0c),lc2=r32(fd,c+0x2c);
  printf("t=%"PRIu64" PCI %s flags=%04x cap=%08x cap2=%08x tls=%04x sta=%04x\n",now(),i?"root":"gpu",flags,lc,lc2,tls,sta);
  need(flags!=0xffff&&(flags&15)==2&&lc!=UINT32_MAX&&(lc&15)>=2&&lc2!=UINT32_MAX&&(lc2&6)==6,"Gen2_capability_guard");
  need(tls!=0xffff&&(tls&15)==2&&sta==0x1041,"TLS_or_stationary_Gen1x4_guard");
 }
}
static void other_fields(void){
 for(unsigned i=0;i<8;i++){
  uint32_t v=bar[recipe[i][0]/4];
  printf("t=%"PRIu64" MMIO offset=%05x raw=%08x mask=%08x desired=%08x\n",now(),recipe[i][0],v,recipe[i][1],recipe[i][2]);
  need(valid(v),"MMIO_invalid");if(i!=5)need((v&recipe[i][1])==recipe[i][2],"Other_recipe_field_drift");
 }
}
int main(int argc,char **argv){
 bool apply=argc==2&&!strcmp(argv[1],"--apply-post-rm-once");
 int lf,bf,df,af;unsigned gc,rc;uint16_t ctl;uint32_t observed,next,got;struct stat st;char gpath[PATH_MAX],rpath[PATH_MAX],*slash;
 setbuf(stdout,NULL);need(argc==1||apply,"Arguments");need(geteuid()==0,"Root_required");
 printf("t=%"PRIu64" MODE=%s NVIDIA_PM_NOT_SERIALIZED\n",now(),apply?"ONE_ATTENDED_APPLY":"READ_ONLY");
 lf=open("/run/lock/dino-p102-native-init-20261205.lock",O_RDWR|O_CREAT|O_CLOEXEC|O_NOFOLLOW,0600);
 need(lf>=0&&fstat(lf,&st)==0&&st.st_uid==0&&!(st.st_mode&022)&&flock(lf,LOCK_EX|LOCK_NB)==0,"Operator_lock");
 need(realpath(GP,gpath)&&realpath(RP,rpath),"PCI_paths");slash=strrchr(gpath,'/');need(slash!=NULL,"PCI_parent");*slash=0;need(!strcmp(gpath,rpath),"Direct_upstream_identity");
 gf=open(GP "/config",O_RDONLY|O_CLOEXEC);rf=open(RP "/config",(apply?O_RDWR:O_RDONLY)|O_CLOEXEC);
 need(gf>=0&&rf>=0&&ids_alive(),"Exact_PCI_IDs");gc=cap(gf);rc=cap(rf);gcap=gc;rcap=rc;pci_guards(gc,rc);
 ctl=r16(rf,rc+0x10);need(ctl!=0xffff&&!(ctl&0x20),"Root_retrain_already_set");
 bf=open(GP "/resource0",(apply?O_RDWR:O_RDONLY)|O_SYNC|O_CLOEXEC);
 need(bf>=0&&fstat(bf,&st)==0&&st.st_size>=0x90000,"BAR0_size");
 bar=mmap(NULL,0x90000,PROT_READ|(apply?PROT_WRITE:0),MAP_SHARED,bf,0);need(bar!=MAP_FAILED,"BAR0_map");
 other_fields();observed=bar[0x8c040/4];need(valid(observed)&&width_ok(observed)&&width_ok(TARGET)&&!guarded(PRIOR,observed,TARGET,MASK,&next),"Exact_LINKCFG_admission");
 printf("t=%"PRIu64" ADMISSION_PASS prior=%08x target=%08x rootctl=%04x\n",now(),observed,next,ctl);
 if(!apply){printf("READ_ONLY_COMPLETE_NO_HARDWARE_WRITES\n");return 0;}
 df=open(BASE,O_RDONLY|O_DIRECTORY|O_CLOEXEC|O_NOFOLLOW);
 need(df>=0&&fstat(df,&st)==0&&st.st_uid==0&&!(st.st_mode&022),"Persistent_directory");
 af=openat(df,LATCH,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC|O_NOFOLLOW,0600);need(af>=0,"Persistent_attempt_latch_exists_or_unwritable");
 need(dprintf(af,"monotonic_ns=%"PRIu64" pid=%ld prior=%08x target=%08x operation=post_rm_8c040_then_one_root_retrain\n",now(),(long)getpid(),PRIOR,TARGET)>0&&fsync(af)==0&&fsync(df)==0,"Persistent_latch_sync");close(af);close(df);
 pci_guards(gc,rc);other_fields();need(r16(rf,rc+0x10)==ctl,"Root_control_changed_before_MMIO");
 observed=bar[0x8c040/4];need(valid(observed)&&width_ok(observed)&&!guarded(PRIOR,observed,TARGET,MASK,&next),"Final_LINKCFG_guard");
 printf("t=%"PRIu64" MMIO_WRITE_BEGIN old=%08x new=%08x\n",now(),observed,next);
 mmio_attempted=true;bar[0x8c040/4]=next;__sync_synchronize();got=bar[0x8c040/4];
 printf("t=%"PRIu64" MMIO_WRITE_RETURN readback=%08x\n",now(),got);need(got==TARGET,"LINKCFG_readback");
 other_fields();need(ids_alive()&&bar[0x8c040/4]==TARGET,"LINKCFG_changed_before_retrain");
 uint16_t ep_now=r16(gf,gc+0x12),rp_now=r16(rf,rc+0x12);
 if(ep_now==0x1041&&rp_now==0x1041){
  need((r16(gf,gc+0x30)&15)==2&&(r16(rf,rc+0x30)&15)==2,"TLS_changed_before_retrain");
  need(r16(rf,rc+0x10)==ctl,"Root_control_changed_before_retrain");
  uint16_t retrain=htole16((uint16_t)(ctl|0x20));printf("t=%"PRIu64" ROOT_RETRAIN_BEGIN prior=%04x target=%04x\n",now(),ctl,ctl|0x20);
  retrain_attempted=true;need(pwrite(rf,&retrain,2,rc+0x10)==2,"Root_retrain_write");
 }else{
  transition_observed=true;
  printf("t=%"PRIu64" LINK_CHANGED_AFTER_MMIO gpu=%04x root=%04x NO_EXTRA_RETRAIN\n",now(),ep_now,rp_now);
 }
 unsigned good=0;for(unsigned i=0;i<22;i++){
  uint16_t ep=r16(gf,gc+0x12),rp=r16(rf,rc+0x12);
  printf("t=%"PRIu64" SAMPLE index=%u gpu=%04x root=%04x\n",now(),i,ep,rp);
  need(ep!=0xffff&&rp!=0xffff,"Link_status_unreadable");
  if((ep&0x3ff)==0x42&&(rp&0x3ff)==0x42&&!(ep&0x800)&&!(rp&0x800))good++;else good=0;
  if(good>=5){printf("t=%"PRIu64" PROVISIONAL_GEN2_X4 CUDA_UNVERIFIED\n",now());return 0;}
  struct timespec delay={.tv_sec=0,.tv_nsec=100000000};while(nanosleep(&delay,&delay)&&errno==EINTR){}
 }fail("Gen2_not_sustained_22_samples");return 4;
}
