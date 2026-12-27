// N 0.23's changed screens: node n23_shot.js firmware.wasm OUT.png
const { boot, sheet, B, E, CELL, ROW } = require("./panel.js"), F = process.argv[2], L = [];
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, k = (z, i) => { z.X.web_keys(1 << i); z.render(1600); z.X.web_keys(0); z.render(1600); };
{ const z = boot(F); z.go("MOVE"); L.push(z.fb()); z.keys(ROW.TUPL); z.turn(E.K4, -8); L.push(z.fb()); }
{ const z = boot(F); mem(z, 1); z.go("PAT"); L.push(z.fb()); z.X.web_buttons(8); z.render(1600); L.push(z.fb()); k(z, CELL[1]); k(z, CELL[3]); L.push(z.fb()); z.X.web_buttons(0); z.render(1600); L.push(z.fb()); }
{ const z = boot(F); mem(z, 1); z.go("VAR"); z.keys(ROW.PTRN); z.tap(B.PLAY); z.go("PAT"); z.X.web_buttons(4); z.render(1600); k(z, CELL[1]); z.X.web_buttons(0); z.render(44100 * 5); L.push(z.fb()); z.tap(B.SEQ); L.push(z.fb()); z.part(3); z.sbtn(B.SEQ); z.X.web_buttons(8); z.render(1600); k(z, CELL[5]); L.push(z.fb()); }
sheet(process.argv[3], L, 3, 2);
