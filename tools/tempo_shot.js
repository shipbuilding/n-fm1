// N 0.10's screens: tools/test.sh tempo_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const D = process.argv[3], z = boot(process.argv[2]), a = [], snap = () => { z.render(8820); a.push(z.fb()); };
const home = () => { z.tap(B.EDIT); z.tap(B.HOME); }, range = () => { home(); z.tap(B.GLO); z.sbtn(B.EDIT); };
range(); snap(); // OFF
z.turn(E.K3, 9); z.turn(E.K1, -2); z.turn(E.K2, 2); z.turn(E.K4, -1); z.tap(B.PLAY); z.render(88200 * 7); snap(); // WALK
z.tap(B.GLO); snap(); // GLOBAL
range(); z.turn(E.K3, -9); z.turn(E.K3, 1); home(); z.tap(B.ARP); z.cc(16, 96); z.cc(17, 87); z.render(66150); snap(); // COND, BY X
range(); z.turn(E.K3, 3); home(); z.tap(B.ARP); z.render(66150); snap(); // BY -Y
z.tap(B.PLAY); range(); home(); z.tap(B.GLO); z.turn(E.K2, 1); z.sbtn(B.EDIT); snap(); // EXT
sheet(D + "/n-0.10-screens.png", a, 3, 2);
