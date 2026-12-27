// N 0.22: only the screen: VAR's numbers big, apart, the tempo in COND where X or Y moves it; the sound, the keys and the store as in 0.21
const fs = require("fs"), { boot, B, E } = require("./panel.js"), F = process.argv[2], O = __dirname + "/../build/old/n-0.21.wasm", BLACK = (a) => a.every((v) => !v);
let fails = 0; const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; }, mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
if (fs.existsSync(O)) {
  const run = (f, m, s) => { const z = boot(f); mem(z, m); let h = 0; z.X.web_buttons(1 << B.PLAY); const L = z.X.web_out_l(), R = z.X.web_out_r(); for (let i = 0; i < s * 44100; i += 16) { if (i === 1600) z.X.web_buttons(0); z.X.web_render(16); const a = new Int32Array(z.X.memory.buffer, L, 16), b = new Int32Array(z.X.memory.buffer, R, 16); for (let j = 0; j < 16; j++) h = Math.imul(h ^ a[j], 16777619) ^ b[j]; } return h; };
  const d = []; for (let m = 0; m < 8; m++) if (run(F, m, m ? 12 : 40) !== run(O, m, m ? 12 : 40)) d.push(m + 1); check(!d.length, "the eight songs sound as in 0.21 " + d);
  const st = (f) => { const z = boot(f); mem(z, 1); for (const p of ["VAR", "COND", "MAP", "RANGE"]) { z.go(p); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 3 - k); z.keys(3); z.keys(9); } return z.save().join(); }; check(st(F) === st(O), "the same turns and keys: the same store");
}
{ const z = boot(F); z.go("VAR"); const ROW = [1, 3, 5, 8, 10]; let bad = [];
  ROW.forEach((k, r) => { z.keys(k); for (const n of [60, -90, 60, 1, 1, 1, 1, 1, 1, 1]) { for (let i = 0; i < 4; i++) z.turn(E.K1 + i, n); for (let i = 1; i < 4; i++) if (!BLACK(z.px(i * 60 - 3, 215, 6, 25))) bad.push(r + ":" + i); } });
  check(!bad.length, "VAR: every number under its own knob, 6 px free to the next one " + bad); }
{ const got = []; for (let m = 0; m < 8; m++) { const z = boot(F); mem(z, m); const by = () => { z.go("RANGE"); const s = z.px(120, 194, 60, 36).join(); return s; }; z.go("COND"); const on = !BLACK(z.px(190, 20, 50, 14)); if (on) { const seen = new Set(); z.tap(B.PLAY); for (const v of [1, 64, 127]) { z.cc(16, v); z.cc(17, v); z.render(88200); seen.add(z.px(190, 20, 27, 14).join()); } check(seen.size === 3, `memory ${m + 1}: X-Y at three places, three tempos on COND`); } got.push(on ? 1 : 0); }
  check(got[0] === 1 && got.includes(0), "COND has the tempo in memories " + got); }
{ const z = boot(F); mem(z, 1); const at = () => !BLACK(z.px(190, 20, 50, 14)), t = []; for (let i = 0; i < 6; i++) { z.go("COND"); t.push(at() ? 1 : 0); z.go("RANGE"); z.turn(E.K3, 1); } check(t.join("") === "011110", "BY OFF X -X Y -Y WALK: " + t); }
console.log(fails ? fails + ' FAILED' : 'ALL PASSED'); process.exit(fails ? 1 : 0);
