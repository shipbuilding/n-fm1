#!/bin/sh
# docs/cheatsheet.pdf and .png, and the Japanese _ja ones, from tools/cheatsheet.html (Chrome; CHROME=its path)
cd "$(dirname "$0")/.." || exit 1
C=${CHROME:-google-chrome}
for l in "" ja; do
  o=docs/cheatsheet${l:+_$l}; u="file://$PWD/tools/cheatsheet.html${l:+#$l}"
  "$C" --headless --disable-gpu --allow-file-access-from-files --no-pdf-header-footer --virtual-time-budget=3000 --print-to-pdf="$PWD/$o.pdf" "$u" || exit 1
  "$C" --headless --disable-gpu --allow-file-access-from-files --hide-scrollbars --window-size=1123,794 --force-device-scale-factor=2 --virtual-time-budget=3000 --screenshot="$PWD/$o.png" "$u" || exit 1
done
