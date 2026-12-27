// Fixtures for store_test.js from N 0.4 .. 0.7: tools/test.sh store_make4.js build/old/n-0.7.wasm tools/fixtures/n-0.7
// (0.8, whose keys begin with PTRN: a last argument 6)
// memories 3 and 6 edited, 8 with all four patterns as full as they go (32 steps of four notes)
const fs = require("fs"), { boot, B, E } = require("./panel.js"), { played, called } = require("./played.js");
const [, , , file, to] = process.argv, z = boot(file);
for (const m of [2, 5, 7]) {
  z.X.web_midi_in(0xc0, m, 0); z.render(4410); z.tap(B.HOME);
  if (m === 7) {
    for (let p = 0; p < 4; p++) { z.tap(B.REC); for (let i = 0; i < 32; i++) { z.keys(i % 12, i % 12 + 4, i % 12 + 7, i % 12 + 11); z.render(4410); } z.X.web_buttons(0); z.tap(B.HOME); z.part(); }
  } else {
    z.turn(E.K2, -21); z.turn(E.K3, 5); z.part(); z.turn(E.K2, -7); z.tap(B.REC); for (const k of [0, 3, 7, 10, 12, 15, 7]) z.keys(k); z.keys(2, 5, 9); z.tap(B.REC);
    z.tap(B.HOME); z.shift(() => { z.keys(2); z.keys(15); }); z.turn(E.K2, 1); z.turn(E.K3, 2); // VAR: DENS c, TRANS d; a WAY and an EVERY
  }
  const s = z.save(); if (m === 7) { fs.writeFileSync(to + ".store", s); console.log(s.length, "bytes"); }
}
const s = fs.readFileSync(to + ".store");
fs.writeFileSync(to + ".json", JSON.stringify({ played: played(file, s), called: called(file, s, +(process.argv[5] || 0)) }));
