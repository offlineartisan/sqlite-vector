#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
: "${RATTLE_DSP:?Set RATTLE_DSP to the rattlecage checkout}"
bazel test --disk_cache="${RATTLE_BAZEL_DISK_CACHE:-$HOME/.cache/rattle-bazel-disk-cache}" --override_module=rattle="$RATTLE_DSP/rattle" --override_module=rattle_dsp_proofs="$RATTLE_DSP/proofs" //:infcheck_test
