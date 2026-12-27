// Fixtures for store_test.js, from an earlier N: tools/test.sh store_make.js build/old/n-0.3.wasm tools/fixtures/n-0.3
// a store with memories 3 and 6 edited, and what that N plays from each of its 8
const fs = require("fs"), { boot, B, E } = require("./panel.js"), { played } = require("./played.js");
const [, , , file, to] = process.argv, z = boot(file);
for (const m of [2, 5]) {
  z.X.web_midi_in(0xc0, m, 0); z.render(4410);
  z.tap(B.HOME); z.turn(E.K1, 45); z.turn(E.K2, -21); z.turn(E.K3, 5);
  z.part(); z.turn(E.K2, -7); z.tap(B.REC); for (const k of [0, 3, 7, 10, 12, 15, 7]) z.keys(k); z.keys(2, 5, 9); z.tap(B.REC);
  z.tap(B.SEQ); z.turn(E.K3, 2); z.turn(E.K2, 3); z.turn(E.K3, -3); z.turn(E.K4, 4); z.turn(E.K1, 1); z.turn(E.K3, 2); z.turn(E.K1, 1); z.turn(E.K3, -2);
  z.part(); z.tap(B.EDIT); z.turn(E.K3, -20); z.tap(B.SEQ); z.turn(E.K4, -2);
  z.tap(B.GLO); z.tap(B.GLO); z.shift(() => z.keys(9)); // snapshot 6 (0.1..: the same key)
  const s = z.save(); if (m === 5) { fs.writeFileSync(to + ".store", s); console.log(s.length, "bytes"); }
}
fs.writeFileSync(to + ".json", JSON.stringify(played(file, fs.readFileSync(to + ".store"))));
