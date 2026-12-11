#!/usr/bin/env python3
"""Read P102 and direct-upstream PCIe status. No register writes or workload launches."""
import argparse
import datetime
import json
import pathlib
import re
import shutil
import subprocess
import sys
import time

PCI = pathlib.Path('/sys/bus/pci/devices')
BDF = re.compile(r'[0-9a-fA-F]{4}:[0-9a-fA-F]{2}:[0-9a-fA-F]{2}\.[0-7]')


def read(path):
    return path.read_text(encoding='ascii').strip()


def decode(raw):
    value = int(raw, 16)
    return {'raw_lnksta': f'{value:04x}', 'speed_code': value & 15,
            'width': (value >> 4) & 63, 'training': bool(value & 0x800)}


def identity(path):
    return read(path / 'vendor') + ':' + read(path / 'device')


def endpoint(bdf):
    path = PCI / bdf
    result = {'bdf': bdf, 'identity': identity(path),
              'current_link_speed': read(path / 'current_link_speed'),
              'current_link_width': int(read(path / 'current_link_width'))}
    exe = shutil.which('setpci')
    if not exe:
        result['raw_status_error'] = 'setpci unavailable; install pciutils separately if needed'
        return result
    try:
        proc = subprocess.run([exe, '-s', bdf, 'CAP_EXP+12.w'],
                              capture_output=True, text=True, timeout=2, check=True)
        raw = proc.stdout.strip()
        if not re.fullmatch(r'[0-9a-fA-F]{4}', raw) or raw.lower() == 'ffff':
            raise ValueError('unreadable PCIe Link Status')
        result.update(decode(raw))
    except (OSError, subprocess.SubprocessError, ValueError) as exc:
        result['raw_status_error'] = type(exc).__name__ + ': ' + str(exc)
    return result


def gen2x4(sample):
    return (sample.get('speed_code') == 2 and sample.get('width') == 4
            and sample.get('training') is False
            and sample['current_link_width'] == 4
            and re.fullmatch(r'5\.0 GT/s(?: PCIe)?', sample['current_link_speed']) is not None)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gpu', help='Full PCI address, for example 0000:01:00.0')
    parser.add_argument('--seconds', type=float, default=0,
                        help='Observation period; default is one sample')
    parser.add_argument('--interval', type=float, default=0.5)
    args = parser.parse_args()
    if not 0 <= args.seconds <= 3600 or not 0.1 <= args.interval <= 60:
        parser.error('seconds must be 0..3600 and interval 0.1..60')
    gpu = args.gpu
    if gpu is None:
        matches = []
        for path in PCI.iterdir():
            try:
                if identity(path).lower() == '0x10de:0x1b07':
                    matches.append(path.name)
            except OSError:
                pass
        if len(matches) != 1:
            parser.error('Expected exactly one P102-100; select its full --gpu address')
        gpu = matches[0]
    if not BDF.fullmatch(gpu):
        parser.error('Use a full PCI domain:bus:device.function address')
    gpu_path = PCI / gpu
    if identity(gpu_path).lower() != '0x10de:0x1b07':
        parser.error('Selected device does not report NVIDIA P102-100 ID 10de:1b07')
    upstream = gpu_path.resolve(strict=True).parent.name
    if not BDF.fullmatch(upstream) or not (PCI / upstream).exists():
        parser.error('Cannot identify the direct upstream PCI device; inspect the topology')
    began = time.monotonic()
    all_qualified = True
    while True:
        left, right = endpoint(gpu), endpoint(upstream)
        known = 'raw_lnksta' in left and 'raw_lnksta' in right
        passed = gen2x4(left) and gen2x4(right) if known else None
        all_qualified = all_qualified and passed is True
        record = {'utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
                  'monotonic_seconds': time.monotonic(), 'gpu': left, 'upstream': right,
                  'paired_gen2_x4_nontraining': passed,
                  'scope': 'Physical link observation only; no CUDA or gaming workload started'}
        print(json.dumps(record, sort_keys=True), flush=True)
        remaining = args.seconds - (time.monotonic() - began)
        if remaining <= 0:
            break
        time.sleep(min(args.interval, remaining))
    return 0 if all_qualified else 2


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (OSError, ValueError) as exc:
        print('Read failed: ' + str(exc), file=sys.stderr)
        sys.exit(2)
