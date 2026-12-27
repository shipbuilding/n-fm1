// KEYS and HOME with a mute: tools/test.sh keys_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const z = boot(process.argv[2]), a = [];
const snap = () => { z.render(4410); a.push(z.fb()); };
z.tap(B.PLAY); z.tap(B.FX); snap(); z.keys(9); z.turn(E.K3, -36); z.keys(4); z.keys(3); snap(); z.tap(B.FX); snap(); z.tap(B.GLO); snap();
sheet(process.argv[3] + "/n-0.8-keys.png", a, 2, 2);
