// N 0.17's two repairs:  tools/test.sh fix17_shot.js build/shots/fix17.png
const { boot, sheet, B, E } = require("./panel.js"), F = process.argv[2], L = [];
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
for (const m of [1, 4]) { const z = boot(F); mem(z, m); z.render(88200); L.push(z.fb()); }
const z = boot(F); mem(z, 2); z.go("RANGE"); z.shift(() => { for (let i = 0; i < 10; i++) { z.render(11025); z.turn(E.PRESETS, 1); } }); z.render(88200); L.push(z.fb()); sheet(process.argv[3], L, 3, 2);
