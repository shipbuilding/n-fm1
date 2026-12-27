#!/bin/sh
# Every tools/*_test.js (but pascal_test.js, PASCAL's own) on build/web/firmware.wasm, with the toolchain
# image's node (none on the Mac is needed).
#   ./fm1 build && tools/test.sh           all of them; REPEAT=10 tools/test.sh: ten times over
#   tools/test.sh cycle_shot.js OUTDIR     one script; OUTDIR inside this folder
# Each test's whole output stays in build/testlog/<when>/<run>/, and one that fails (or ends without a word) is named at
# the end, with its exit code and its last lines, and in build/testlog/<when>/failed.
# The image is for amd64: now and then the Mac's translator (Rosetta) itself ends node in the middle of a test ("BasicBlock
# requested for unrecognized address", exit 133; seen once in 15 x 19 tests of N 0.10). Ended by a signal, a test is run once more and that is said
cd "$(dirname "$0")/.." || exit 1
run() { docker run --rm --platform linux/amd64 -u "$(id -u):$(id -g)" -v "$PWD:/work" -w /work "${FOMA_IMAGE:-konsumer/foma-toolchain}" "$@"; }
if [ $# -gt 0 ]; then
  s=$1; shift
  run node "tools/$s" build/web/firmware.wasm "$@"; exit
fi
L=build/testlog/$(date +%Y%m%d-%H%M%S); mkdir -p "$L"; cp build/web/firmware.wasm "$L/"; : > "$L/failed"
i=1; while [ $i -le "${REPEAT:-1}" ]; do mkdir -p "$L/$i"; i=$((i + 1)); done
# six at a time, all the runs' tests in one queue, each into its own file; then all their output
run sh -c 'for i in $(seq '"${REPEAT:-1}"'); do ls tools/*_test.js | grep -v pascal_test | sed "s/^/$i /"; done | xargs -P 6 -L 1 sh -c "o='"$L"'/\$0/\$(basename \$1).log; node \$1 '"$L"'/firmware.wasm > \$o 2>&1; e=\$?; if [ \$e -gt 128 ]; then mv \$o \$o.crash; echo exit \$e >> \$o.crash; node \$1 '"$L"'/firmware.wasm > \$o 2>&1; e=\$?; fi; echo exit \$e >> \$o"' || echo "docker ended with $?" >> "$L/failed"
i=1; while [ $i -le "${REPEAT:-1}" ]; do
  for t in tools/*_test.js; do
    n=$(basename "$t"); o=$L/$i/$n.log; [ "$n" = pascal_test.js ] && continue
    [ "${REPEAT:-1}" = 1 ] && { echo "== $n"; cat "$o"; }
    grep -q "ALL PASSED" "$o" 2>/dev/null && grep -q "^exit 0" "$o" || { echo "run $i: $n"; grep -E "^FAIL|Error" "$o"; tail -3 "$o"; } >> "$L/failed"
  done
  i=$((i + 1))
done
ls "$L"/*/*.crash 2>/dev/null | sed "s/^/node was ended by a signal, run once more: /"
if [ -s "$L/failed" ]; then echo "SOME FAILED ($L/failed)"; cat "$L/failed"; exit 1; fi
echo "EVERY TEST PASSED, ${REPEAT:-1} x ($L)"
