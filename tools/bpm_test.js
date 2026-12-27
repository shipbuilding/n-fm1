// N 0.13: the tempo in every page's header; SEL + PRESETS turns it from any page; every BPM of 40..240.
//   node bpm_test.js firmware.wasm
const fs = require("fs"), { boot, bootCH, old1, ons, isMain, oneGroup, bpmOf, CLK, B, E } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], OLD = __dirname + "/../build/old/n-0.12.wasm", J = JSON.stringify;
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const temp = (z, n) => z.shift(() => z.turn(E.PRESETS, n)), slow = (z, n) => z.shift(() => { for (let i = 0; i < Math.abs(n); i++) { z.render(11025); z.turn(E.PRESETS, Math.sign(n)); } });
const big = (z) => z.px(138, 0, 45, 21).join(), small = (z) => z.px(180, 22, 58, 14).join(), start = (z) => { z.out.length = 0; z.tap(B.PLAY); };
const ONE = oneGroup(F); ONE.fill(64, 1096 + 864 + 8 * 516 + 8, 1096 + 864 + 8 * 516 + 48);
const saved = (z) => bpmOf(z.save()[CLK]), with_ = (v) => { const s = old1(); s[CLK] = v; return s; };
const GREEN = (l) => l.split(",").filter((v) => (v >> 5 & 63) > 55 && v >> 11 < 20).length, WHITE = (l) => l.split(",").filter((v) => +v === 0xffff).length;
{ // on VAR
  const z = boot(F, old1()), a = big(z); check(isMain(z) && WHITE(a) > 60, "VAR has it, white, stopped"); start(z); z.render(44100); check(big(z) === a, "and playing");
  slow(z, 1); const b = big(z); check(b !== a && isMain(z), "SEL + PRESETS: another number, VAR stays"); z.tap(B.PLAY); slow(z, 1); check(saved(z) === 122, "two detents: 122, a BPM each (0.12 had none at 122)"); slow(z, -2); check(big(z) === a && saved(z) === 120, "two back: 120");
  z.shift(() => { for (let i = 0; i < 10; i++) { z.X.web_encoder(E.PRESETS, 1); z.render(880); } }); const q = saved(z); check(q > 180, `ten fast ones: ${q}`); temp(z, 99); check(saved(z) === 240, "240 at most"); temp(z, -99); temp(z, -99); check(saved(z) === 40, "40 at least");
  const slot = z.save(); check(slot[4] === old1()[4], "the memory is the same one"); 
}
{ // every BPM, in the store and on the screen, there again after power off; what plays
  const seen = new Set(); let ok = 0, z = boot(F, with_(0)); for (let b = 40; b <= 240; b++) { seen.add(big(z)); if (b < 240) slow(z, 1); } check(seen.size === 201, `40 .. 240 one by one: ${seen.size} numbers`);
  for (const v of [0, 1, 51, 52, 127, 128, 129, 170, 200]) { const y = boot(F, with_(v)), s = y.save(); if (s[CLK] === v) ok++; } check(ok === 9, "TEMPO as saved, there again"); check(big(boot(F, with_(230))) === big(boot(F, with_(51))), "nonsense there: 120");
  for (const bpm of [53, 122, 187]) { const y = bootCH(F, ONE); y.go("TUPL"); for (let t = 0; t < 4; t++) { y.turn(E.K3, -40); y.part(); } y.tap(B.HOME); y.shift(() => { for (let i = 0; i < Math.abs(bpm - 120); i++) { y.render(11025); y.turn(E.PRESETS, Math.sign(bpm - 120)); } }); const t = y.now(); start(y); y.render(44100 * 12); const d = ons(y.out, 0).map((m) => m[0]), n = 16, r = n * 15 * 44100 / (d[n + 4] - d[4]); check(Math.abs(r - bpm) < bpm * 0.004, `${bpm}: it plays at ${r.toFixed(2)}`); }
  if (fs.existsSync(OLD)) for (const v of [null, 20, 90]) check(J(played(F, with_(v === null ? 51 : v), 6)) === J(played(OLD, with_(v === null ? 51 : v), 6)), `a store of 0.12, TEMPO ${v === null ? "120" : bpmOf(v)}: every memory plays as there`);
}
{ // from every page
  const go = { MOVE: ["HOME"], CH: ["HOME", "HOME"], OSC: ["EDIT"], VOICE: ["EDIT", "EDIT"], MTX: ["EDIT", "EDIT", "EDIT"], ENV: ["ENV"], LFO: ["LFO"], LFO2: ["LFO", "LFO"], GLOBAL: ["GLO"], RANGE: ["GLO", "GLO"], COND: ["ARP"], MAP: ["ARP", "ARP"], SNAP: ["ARP", "ARP", "ARP"], CYC: ["SEQ"], PAT: ["SEQ", "SEQ"], TOOLS: ["SEQ", "SEQ", "SEQ"], TUPLET: ["SEQ", "SEQ", "SEQ", "SEQ"], KEYS: ["FX"] }, bad = [];
  for (const [n, bs] of Object.entries(go)) { const z = boot(F, old1()), small = (z) => (n === "KEYS" ? z.px(180, 20, 58, 14) : /GLOBAL|RANGE/.test(n) ? z.px(0, 37, 240, 110) : z.px(0, 20, 200, 14)).join(), said = !/KEYS|GLOBAL|RANGE/.test(n); bs.forEach((b) => z.tap(B[b])); z.render(88200); const t = z.px(90, 2, 80, 18).join(), a = small(z), s0 = z.save(); if (n === "KEYS") z.tap(B.FX); /* (SAVE closes it) */ z.render(88200); const a1 = small(z); slow(z, 3); z.render(88200); const b = small(z); if (said) { z.render(66150); if (small(z) !== a) bad.push(n + " stays"); } const t1 = z.px(90, 2, 80, 18).join(), s = z.save(); let d = 0; s.forEach((v, i) => (d += v !== s0[i])); if ((!said && WHITE(a) < 20) || a1 !== a || b === a || t !== t1 || bpmOf(s[CLK]) !== 123 || d > 1) bad.push(n + ` ${WHITE(a)} ${bpmOf(s[CLK])} ${d}`); }
  check(!bad.length, `on every page: KEYS, GLOBAL, RANGE the number, the others for three seconds; turned to 123, nothing else in the store changed ${bad}`);
  const z = boot(F, old1()); z.tap(B.GLO); slow(z, 5); const k = z.px(0, 178, 60, 54).join(), m = z.px(0, 37, 240, 30).join(); z.tap(B.HOME); z.tap(B.GLO); check(k === z.px(0, 178, 60, 54).join() && m === z.px(0, 37, 240, 30).join(), "GLOBAL: its knob and line follow"); slow(z, -5); z.turn(E.K1, 1); check(saved(z) === 121, "and its KNOB1 is still TEMPO");
}
{ // PRESETS alone, a dialog, REC
  const z = boot(F, old1()), a = big(z); z.turn(E.PRESETS, 1); const s = z.save(); z.render(88200); check(s[4] === 1 && s[CLK] === 51 || s.findIndex((v, i) => v !== old1()[i]) >= 0 && big(z) === a, "PRESETS alone: the memory, not the tempo");
  const r = boot(F, ONE); r.tap(B.SEQ); r.tap(B.SEQ); r.tap(B.REC); r.keys(5); r.render(8000); const p = r.px(0, 37, 240, 108).join(); slow(r, 2); r.render(88200); check(r.px(0, 37, 240, 108).join() === p, "recording: SEL + PRESETS is no rest"); r.tap(B.REC); check(saved(r) === 122, "but the tempo");
}
{ // TEMPO RANGE; SYNC
  const z = boot(F, ONE); z.go("RANGE"); z.turn(E.K3, 1); z.go("VAR"); z.render(8820); const m = big(z); check(isMain(z) && GREEN(m) > 60 && !WHITE(m), "TEMPO RANGE on: green"); z.turn(E.SELECT, 30); z.render(66150); check(big(z) !== m, "X turned: the number goes with it"); const n = big(z); slow(z, 10); z.render(66150); check(big(z) !== n && saved(z) === 130, "SEL + PRESETS moves TEMPO, and the range with it");
  const e = boot(F, ONE); e.tap(B.GLO); e.turn(E.K2, 1); e.tap(B.HOME); if (!isMain(e)) e.tap(B.HOME); e.render(88200); const none = big(e); check(!WHITE(none), "EXT, no clock: grey --"); const clk = (n, f) => { for (let i = 0; i < n; i++) { e.X.web_midi_in(0xf8, 0, 0); e.render(f); } }; clk(150, 736); const c = big(e); let still = 0, was = c; for (let i = 0; i < 20; i++) { for (let k = 0; k < 6; k++) clk(1, 720 + (k % 2) * 32); const g = big(e); still += g !== was; was = g; } check(c !== none, "EXT 150: a number"); check(still <= 1, `a clock that wobbles by 4 %: it stays still (${still} changes in 5 s)`);
  slow(e, 3); check(e.save()[CLK] === ONE[CLK], "SEL + PRESETS: nothing"); e.render(88200); check(big(e) === none, "the clock stopped: --");
  const y = boot(F, ONE); y.tap(B.GLO); y.turn(E.K2, 2); y.tap(B.HOME); if (!isMain(y)) y.tap(B.HOME); y.render(8820); check(big(y) === none, "NOTE: --"); y.tap(B.GLO); y.turn(E.K2, -9); y.tap(B.HOME); if (!isMain(y)) y.tap(B.HOME); check(big(y) === big(boot(F, ONE)), "INT again: TEMPO");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
