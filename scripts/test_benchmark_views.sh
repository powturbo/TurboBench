#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
FIXTURE="$ROOT/scripts/fixtures/benchmark_p4_sample.md"
TBOUT="$(mktemp -d)"
trap 'rm -rf "$TBOUT"' EXIT

if ! python3 -c "import matplotlib" 2>/dev/null; then
  python3 -m pip install --user --break-system-packages -q -r scripts/requirements.txt 2>/dev/null \
    || python3 -m pip install -q -r scripts/requirements.txt
fi

cp "$FIXTURE" "$TBOUT/benchmark.md"
python3 scripts/bench_views.py "$TBOUT/benchmark.md" --benchmark --out-dir "$TBOUT"

grep -q '**All**' "$TBOUT/benchmark.md"
grep -q 'linux-aarch64 (2)' "$TBOUT/benchmark.md"
nav_count="$(grep -c 'bench-views:platform-nav' "$TBOUT/benchmark.md" || true)"
if [[ "$nav_count" -ne 1 ]]; then
  echo "expected 1 platform nav line at top, got $nav_count" >&2
  exit 1
fi
grep -q '## Platform: \[linux-aarch64\]' "$TBOUT/benchmark.md"

test -f "$TBOUT/bench_linux-aarch64/benchmark_CSize.md"
test -f "$TBOUT/bench_linux-aarch64_2/benchmark_CSize.md"
test -f "$TBOUT/bench_linux-aarch64/charts/benchmark_speed_vs_ratio.png"

echo "test_benchmark_views.sh OK → $TBOUT"