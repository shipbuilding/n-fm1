// N 0.24's changed screens: node n24_shot.js firmware.wasm OUT.png
const { boot, sheet, B, E } = require("./panel.js"), F = process.argv[2], L = [], mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
const held = (z, f) => { z.X.web_buttons(8); z.render(1600); f && f(); L.push(z.fb()); z.X.web_buttons(0); z.render(1600); };
{ const z = boot(F); mem(z, 1); z.go("MAP"); L.push(z.fb()); z.turn(E.K2, 6); z.turn(E.K3, 40); L.push(z.fb()); held(z); held(z, () => z.turn(E.K2, 1)); z.go("COND"); z.X.web_midi_in(0xb0, 16, 100); z.render(4410); L.push(z.fb()); }
{ const z = boot(F); z.go("MAP"); L.push(z.fb()); z.turn(E.K1, 3); z.turn(E.K2, 7); z.turn(E.K4, -20); L.push(z.fb()); held(z); for (let i = 7; i >= 0; i--) { z.turn(E.K2, -20); z.turn(E.K2, i); z.turn(E.K3, 9 + i); z.turn(E.K4, -30); } z.go("COND"); L.push(z.fb()); }
sheet(process.argv[3], L, 3, 2);
