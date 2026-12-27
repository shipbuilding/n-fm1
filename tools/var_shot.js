// VAR's screens: tools/test.sh var_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const z = boot(process.argv[2]), out = process.argv[3], a = [];
const snap = (n = 4410) => { z.render(n); a.push(z.fb()); };
z.tap(B.HOME); snap(); z.tap(B.PLAY); z.turn(E.K3, 3); z.turn(E.K1, 2); z.turn(E.K3, 2); snap(50000); z.keys(1, 8); z.keys(17); snap();
z.render(88200); snap(); z.X.web_keys(1); z.render(15000); for (const k of [2, 4, 5]) { z.X.web_keys(1 | 1 << k); z.render(2205); z.X.web_keys(1); z.render(2205); } z.X.web_keys(0); z.render(2205); snap();
z.tap(B.HOME); z.turn(E.K2, -9); z.tap(B.HOME); z.keys(25); snap(); z.X.web_buttons(0); z.keys(22); z.keys(24); snap(); z.tap(B.PLAY); snap();
sheet(out + "/var.png", a, 4, 1); sheet(out + "/var_big.png", [a[4], a[2]], 2, 2);
