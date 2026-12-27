// 0.21 above, 0.22 below: VAR's rows' numbers at their widest, KEYS, COND of the songs whose tempo X or Y moves:  tools/test.sh n22_shot.js build/shots/n-0.22.png
const { boot, sheet, B, E } = require("./panel.js"), OLD = __dirname + "/../build/old/n-0.21.wasm", L = [];
for (const F of [OLD, process.argv[2]]) { const z = boot(F), sh = () => { z.render(8820); L.push(z.fb()); }; z.X.web_midi_in(0xc0, 1, 0); z.render(8820);
  const ROW = [1, 3, 5, 8, 10]; z.go("VAR"); z.keys(ROW[4]); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 40); sh(); z.keys(ROW[0]); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 60); sh(); z.keys(ROW[3]); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, -40); sh(); z.keys(ROW[2]); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 2 + (k & 1) * 2); sh(); z.keys(ROW[4]); z.X.web_buttons(1 << B.FX); sh(); z.X.web_buttons(0); z.render(3200);
  const y = boot(F); y.tap(B.PLAY); y.go("COND"); y.cc(17, 127); y.render(44100 * 2); L.push(y.fb()); }
sheet(process.argv[3], L, 6, 2);
