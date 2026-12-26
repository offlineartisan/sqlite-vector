#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/prove.sh
scratch=${SCRATCH:-$HOME/scratch}
mkdir -p "$scratch"
work=$(mktemp -d "$scratch/half-distance-XXXXXX")
trap 'rm -rf "$work"' EXIT
cp scripts/{compare.py,run.c} "$work/"
git -C .. archive HEAD src libs |tar -x -C "$work"
git -C .. show HEAD:src/distance-avx2.c > "$work/base.c"
git -C .. show "${TOPIC:-perf/avx2-inf-mask}:src/distance-avx2.c" > "$work/opt.c"
cd "$work"
for a in base opt; do
    gcc -O3 -fPIC -mavx2 -mfma -ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Ilibs -DSOURCE=\"$a.c\" run.c -lm -o "$a"
    "./$a" > "$a.bin"
    size -A "$a" | grep '^.text'
done
cmp base.bin opt.bin
python3 compare.py
