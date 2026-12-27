// PAT's screens: tools/test.sh pat_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const z = boot(process.argv[2]), out = process.argv[3], a = [];
const snap = (n = 4410) => { z.render(n); a.push(z.fb()); };
z.tap(B.SEQ); z.tap(B.SEQ); snap(); z.turn(E.K2, 5); z.keys(4, 7, 11, 14); z.turn(E.K2, -1); snap(); z.turn(E.K1, 12); snap(); z.tap(B.PLAY); snap(30000);
z.part(); snap(); z.part(); snap(); z.part(); snap(30000); z.turn(E.K4, -5); snap(20000);
sheet(out + "/pat.png", a, 4, 1); sheet(out + "/pat_big.png", [a[1], a[6]], 2, 2);
