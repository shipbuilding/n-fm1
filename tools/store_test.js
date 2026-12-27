// The store: what N 0.1, 0.2 and 0.3 saved (tools/fixtures, by store_make.js) is read, plays the same, and stays.
//   node store_test.js firmware.wasm
const fs = require("fs"), { boot, old1 } = require("./panel.js"), { played, called } = require("./played.js");
const F = process.argv[2], D = __dirname + "/fixtures/";
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const SNAP = 1096 + 864 + 8 * 516 + 8 + 320 + 16, J = JSON.stringify, rel = (a) => a.map((n) => [n[0] - a[0][0], ...n.slice(1)]), fresh = played(F, null);
for (const v of ["0.3", "0.2", "0.1"]) {
  const old = new Uint8Array(fs.readFileSync(D + `n-${v}.store`)), want = JSON.parse(fs.readFileSync(D + `n-${v}.json`)), got = played(F, old);
  for (let m = 0; m < 8; m++) {
    const edited = m === 2 || m === 5;
    if (edited) check(J(got[m]) === J(want[m]) && want[m].length > 10, `${v}: memory ${m + 1}${edited ? " (edited)" : ""} plays as it did (${want[m].length} notes)`);
    else check(J(got[m]) === J(fresh[m]), `${v}: memory ${m + 1}, never touched, is this N's own`);
  }
  // SAVE writes the new form; from it the same again
  const z = boot(F, old); z.X.web_midi_in(0xc0, 5, 0); z.render(4410); const s = z.save(), again = played(F, s);
  check(s.length <= 12276 && s.length !== old.length, `${v}: saved anew, ${s.length} bytes of 12276`);
  check(J(again) === J(got), `${v}: and from that the same`);
}
for (const v of ["0.11", "0.10", "0.9", "0.8", "0.7", "0.4"]) { // one pattern a part, four rows of VAR
  const old = new Uint8Array(fs.readFileSync(D + `n-${v}.store`)), want = JSON.parse(fs.readFileSync(D + `n-${v}.json`)), un = played(F, old);
  for (const m of [0, 1, 3, 4, 6]) check(J(un[m]) === J(fresh[m]) && J(un[m]) !== J(want.played[m]), `${v}: memory ${m + 1}, never touched, is this N's new one`);
  for (const m of [1, 3, 4, 6]) old[SNAP + (m * 16 + 15) * 34 + 33] ^= 1; // (3, 6 and 8 have been edited; snapshot 16, empty: where its Y would be. Now they are changed ones)
  const got = played(F, old), c = called(F, old);
  for (let m = 1; m < 8; m++) check(J(got[m]) === J(want.played[m]) && want.played[m].length > 10, `${v}: memory ${m + 1} plays as it did (${want.played[m].length} notes)`);
  c.forEach((x, i) => check(J(rel(x)) === J(rel(want.called[i])) && x.length > 3, `${v}: memory ${[3, 6, 8][i]}, VAR's cells as they were (${x.length} notes)`));
  for (const m of [5, 7]) { const z = boot(F, old); z.X.web_midi_in(0xc0, m, 0); z.render(4410); const s = z.save(); check(s.length <= 12276 && J(played(F, s)) === J(got) && J(called(F, s)) === J(c), `${v}: memory ${m + 1} saved anew, ${s.length} bytes, and from that the same`); }
}
{ // memory 1 of 0.11 with one value changed: it stays
  const s = old1(), want = JSON.parse(fs.readFileSync(D + "n-0.11.json")).played[0], got = played(F, s)[0];
  check(J(got) === J(want), `0.11: memory 1 with one value changed stays, and plays as it did (${want.length} notes)`);
  const z = boot(F, s); check(J(played(F, z.save())[0]) === J(want), "and saved anew, still");
}
{ // a store cut short, or of something else: the factory's
  const old = new Uint8Array(fs.readFileSync(D + "n-0.3.store"));
  check(J(played(F, old.slice(0, 9000), 2)[2]) === J(played(F, null, 2)[2]), "a store of another length: the factory memories");
  const bad = old.slice(); bad[0] ^= 1; check(J(played(F, bad, 2)[2]) === J(played(F, null, 2)[2]), "another mark at its head: the factory memories");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
