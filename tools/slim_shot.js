// N 0.11's screens: tools/test.sh slim_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const D = process.argv[3], z = boot(process.argv[2]), a = [], snap = () => { z.render(4410); a.push(z.fb()); };
const G = [14, 16, 18, 19, 21, 23], fx = (k) => { z.X.web_buttons(1 << B.FX); z.render(1600); z.keys(k); z.X.web_buttons(0); z.render(1600); };
z.tap(B.HOME); z.keys(2); z.keys(10); z.keys(20); z.tap(B.PLAY); z.turn(E.K3, 3); z.turn(E.K1, -9); z.turn(E.K3, 2); z.render(30000); fx(G[1]); z.keys(13); z.turn(E.K1, -9); snap(); // VAR: DENS and PTRN by themselves, B and TRANS b waiting
z.render(88200 - 40000); snap();
z.sbtn(B.EDIT); z.tap(B.OCTUP); snap(); // CELL on PTRN
z.tap(B.HOME); z.tap(B.FX); z.X.web_keys(1 << G[0]); z.render(20000); for (const c of [2, 4]) { z.X.web_keys(1 << G[0] | 1 << G[c]); z.render(1600); z.X.web_keys(1 << G[0]); z.render(1600); } snap(); z.X.web_keys(0); z.render(1600); z.tap(B.FX); // KEYS: a route
snap(); z.tap(B.GLO); z.turn(E.K3, 8); snap();
sheet(D + "/n-0.11-screens.png", a, 3, 2);
