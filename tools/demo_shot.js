// VAR of the eight factory memories, playing, in d (the unison):  tools/test.sh demo_shot.js build/shots/n-0.14-memories.png
const { boot, B, ROW, CELL, sheet } = require("./panel.js"), a = [];
for (let m = 0; m < 8; m++) { const z = boot(process.argv[2]); if (m) { z.X.web_midi_in(0xc0, m, 0); z.render(8820); } z.tap(B.PLAY); z.render(88200 * 12 + 30000); a.push(z.fb()); }
sheet(process.argv[3], a, 4, 2);
