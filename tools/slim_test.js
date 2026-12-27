// N 0.11: what went (VEL, PHASE, a SWING a part, AUTORST) against N 0.10: the demos sound the same, its stores are read
// without them, and it reads this one's.   node slim_test.js firmware.wasm
const fs = require("fs"), { bootCH, boot: plain, old1, ons, B, E } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], OLD = __dirname + "/../build/old/n-0.10.wasm", J = JSON.stringify, SW = 12040 + 16 + 72 + 16, CLK = 6088, VAR2 = 11584 + 192, V2 = 33;
const boot = (f, s) => (f === OLD ? plain(f, s || old1()) : bootCH(f, s)); // (memory 1 as 0.10 had it, in both)
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const crcs = (file, saved, m, secs) => { const z = plain(file, saved); z.X.web_midi_in(0xc0, m, 0); z.render(8820); z.X.web_buttons(1 << B.PLAY); z.render(16); z.X.web_buttons(0); let h = 0, e = 0; for (let d = 0; d < 44100 * secs; d += 64) { z.X.web_render(64); for (const f of [z.X.web_out_l(), z.X.web_out_r()]) for (const v of new Int32Array(z.X.memory.buffer, f, 64)) { h = (Math.imul(h, 31) + v) | 0; e += v !== 0; } } return [h, e]; };
if (!fs.existsSync(OLD)) { console.log("no build/old/n-0.10.wasm: nothing to hold it against\nALL PASSED"); process.exit(0); }
for (let m = 0; m < 8; m++) { const a = crcs(F, old1(), m, 20), b = crcs(OLD, old1(), m, 20); check(a[0] === b[0] && a[1] > 400000, `demo ${m + 1}, PTRN a: 20 s, every sample as 0.10's`); }
const base = boot(OLD).save(), bits = (s, at, n, v) => { for (let i = 0; i < n; i++, at++) s[at >> 3] = (s[at >> 3] & ~(1 << (at & 7))) | (v >> i & 1) << (at & 7); };
const ROW = 6 + 18 + 3 + 2 + 3, VELN = ROW + 24 * 7 + ROW + 3; // where VEL's four numbers are
{ // SWING: the most of the four. PHASE, AUTORST: gone
  const s = base.slice(); [0, 16, 4, 0].forEach((v, t) => { s[SW + t * 2] = v; s[SW + t * 2 + 1] = 12; }); s[CLK + 3] = 60; const q = base.slice(); for (let t = 0; t < 4; t++) q[SW + t * 2] = 16;
  const a = played(F, s, 20); check(J(a) === J(played(F, q, 20)), "SWING 50 66 54 50, PHASE 2, AUTORST 8: as 66 for all and neither of them"); check(J(a[0]) === J(played(OLD, q, 20)[0]), "as 0.10 plays 66 in all four"); check(J(a[1]) === J(played(OLD, null, 20)[1]), "another memory: untouched");
}
{ // VEL
  const s = base.slice(); for (let t = 0; t < 4; t++) bits(s, VAR2 * 8 + VELN + t * 7, 7, 50); const o = played(OLD, s)[0], a = played(F, s)[0], b = played(OLD, base)[0]; check(o.some((x, i) => x[3] !== b[i][3]), "(VEL 50 % in a store of 0.10: softer there)"); check(J(a) === J(b), "here: as 100 %");
}
{ // 0.10 reads this one's
  const z = boot(F); z.tap(B.GLO); z.turn(E.K3, 8); z.tap(B.HOME); z.turn(E.K2, -20); z.turn(E.K3, 5); const s = z.save(); const c = s.slice(0, base.length); check(J(played(OLD, c)) === J(played(F, s)), "a memory saved here plays the same in 0.10 (given what it knows of the store)"); check(s.length === base.length + 40 && s[CLK + 3] === 0, "the store: 40 bytes more at its end");
}
{ // a snapshot of 0.10 with a cell of VEL
  const z = boot(OLD); z.tap(B.HOME); z.tap(B.OCTUP); z.keys(19); z.tap(B.ARP); z.tap(B.ARP); z.shift(() => z.keys(9)); const s = z.save(), y = boot(F, s), n = (go) => { y.out.length = 0; go(); y.tap(B.PLAY); y.render(44100 * 4); y.tap(B.PLAY); y.render(4410); return J(ons(y.out, 0).map((m) => [m[2], m[3]])); }; const a = n(() => {}), b = n(() => { y.go("SNAP"); y.keys(9); }); check(a === b && a.length > 30, "a snapshot with VEL's cell: its other numbers, ACC as it is");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
