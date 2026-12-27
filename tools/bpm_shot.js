// N 0.13's screens: tools/test.sh bpm_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const D = process.argv[3], z = boot(process.argv[2]), a = [], snap = () => { z.render(4410); a.push(z.fb()); };
const temp = (n) => z.shift(() => z.turn(E.PRESETS, n));
z.tap(B.PLAY); z.render(88200); snap(); // VAR
temp(2); snap(); // SEL + PRESETS
z.tap(B.GLO); z.turn(E.K4, 1); z.sbtn(B.EDIT); z.turn(E.K3, 9); z.turn(E.K1, -8); z.turn(E.K2, 8); z.turn(E.K4, -3); z.tap(B.HOME); z.tap(B.HOME); z.render(88200 * 3); if (!require("./panel.js").isMain(z)) z.tap(B.HOME); snap(); // WALK, MOD
z.tap(B.GLO); z.sbtn(B.EDIT); z.turn(E.K3, -9); z.tap(B.HOME); z.turn(E.K4, -1); z.turn(E.K2, 1); z.tap(B.HOME); const clk = (n, f) => { for (let i = 0; i < n; i++) { z.X.web_midi_in(0xf8, 0, 0); z.render(f); } }; clk(100, 832); a.push(z.fb()); // EXT 132.5
z.tap(B.GLO); z.turn(E.K2, -1); z.tap(B.HOME); z.tap(B.HOME); z.render(88200); snap(); // CH
temp(3); snap();
z.tap(B.EDIT); z.render(88200); snap(); z.tap(B.GLO); snap(); z.turn(E.K4, 1); z.tap(B.ARP); snap(); z.tap(B.FX); snap(); z.tap(B.FX);
z.tap(B.GLO); z.sbtn(B.EDIT); snap(); z.turn(E.K3, 1); z.tap(B.HOME); z.tap(B.ARP); z.cc(16, 90); z.render(44100); snap();
sheet(D + "/n-0.13-screens.png", a, 4, 2);
sheet(D + "/n-0.13-var.png", [a[0]], 1, 4);
