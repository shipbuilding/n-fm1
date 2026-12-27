// N 0.19's OCT:  tools/test.sh n19_shot.js build/shots/n-0.19-screens.png
const { boot, sheet, B, E } = require("./panel.js"), F = process.argv[2], L = [];
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
const z = boot(F); mem(z, 1); z.go("PAT"); L.push(z.fb()); z.tap(B.OCTUP); z.render(4410); L.push(z.fb()); z.keys(16); z.render(4410); L.push(z.fb());
z.go("OSC"); z.tap(B.OCTDN); z.tap(B.OCTDN); z.tap(B.OCTDN); z.render(8820); L.push(z.fb()); z.go("PAT"); z.shift(() => z.turn(E.SELECT, 2)); z.render(4410); L.push(z.fb()); z.part(3); z.tap(B.OCTUP); z.go("CH"); z.render(4410); L.push(z.fb());
sheet(process.argv[3], L, 3, 2);
