// VAR with PTRN and VEL, CELL, PAT: tools/test.sh ptrn_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const z = boot(process.argv[2]), a = [], snap = () => { z.render(4410); a.push(z.fb()); };
const toVar = () => { z.tap(B.EDIT); z.tap(B.HOME); z.tap(B.HOME); };
z.tap(B.HOME);
z.shift(() => z.keys(1)); z.tap(B.SEQ); z.tap(B.SEQ); for (const k of [12, 9, 7, 4, 2, 0, 14]) z.keys(k); toVar();
z.shift(() => z.keys(2)); z.part(); z.tap(B.SEQ); z.tap(B.SEQ); for (const k of [0, 5, 0, 7]) z.keys(k); z.part(3); toVar(); z.keys(1);
z.turn(E.K1, -9); z.turn(E.K3, 3); z.tap(B.PLAY); z.render(20000); z.keys(2); snap();
z.tap(B.OCTUP); snap(); z.sbtn(B.EDIT); z.keys(19); z.turn(E.K2, -20); snap();
z.keys(2); snap(); z.tap(B.SEQ); snap(); z.tap(B.HOME); snap();
sheet(process.argv[3] + "/n-0.8-ptrn.png", a, 3, 2);
