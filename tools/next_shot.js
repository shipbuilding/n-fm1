// N 0.9's screens: tools/test.sh next_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const D = process.argv[3], z = boot(process.argv[2]), a = [], snap = () => { z.render(4410); a.push(z.fb()); };
const home = () => { z.tap(B.EDIT); z.tap(B.HOME); }, tool = (b, n) => { home(); for (let i = 0; i < n; i++) z.tap(b); z.sbtn(B.EDIT); };
z.tap(B.SEQ); z.turn(E.K1, 2); z.turn(E.K4, 5); z.turn(E.K2, 3); z.turn(E.K3, 9); z.turn(E.K2, 2); z.turn(E.K3, 3); z.turn(E.K1, 1); z.turn(E.K4, 4); z.turn(E.K2, -3); z.turn(E.K3, 5);
z.tap(B.PLAY); z.render(50000); snap(); // CYC
tool(B.ARP, 1); z.turn(E.K3, -2); z.turn(E.K4, 1); z.render(88200 * 3); snap(); z.turn(E.K4, -1); // AUTO
tool(B.ARP, 2); z.turn(E.K1, 4); z.keys(4); z.keys(0); z.tap(B.FX); z.keys(25); z.tap(B.FX); z.render(88200 * 2); snap(); // SHOW
tool(B.SEQ, 2); z.turn(E.K1, 3); z.turn(E.K2, 5); snap(); z.turn(E.K1, -3); z.turn(E.K2, -5); // TOOLS
tool(B.SEQ, 3); z.turn(E.K1, 10); z.part(); z.turn(E.K2, 3); z.part(2); z.turn(E.K1, 16); snap(); // SWING
home(); z.tap(B.FX); z.keys(16); z.render(88200); snap(); // KEYS
sheet(D + "/n-0.9-screens.png", a, 3, 2);
a.length = 0;
for (let m = 0; m < 8; m++) { const y = boot(process.argv[2]); y.X.web_midi_in(0xc0, m, 0); y.render(8820); y.tap(B.HOME); y.render(4410); a.push(y.fb()); }
sheet(D + "/n-0.9-demos.png", a, 4, 2);
