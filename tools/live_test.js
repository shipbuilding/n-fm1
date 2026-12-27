// N 0.9: CYC's ? and rest, TOOLS, the pattern groups from KEYS, UNDO TOP TAP, the keys that transpose on HOME.
//   node live_test.js firmware.wasm
const { bootCH: boot, ons, oneGroup, B, E, ROW, CELL } = require("./panel.js");
const F = process.argv[2], BAR = 88200, A = 7, BB = 9, UNDO = 25, TOP = 22, TAP = 20; // (the row picked is PTRN, as from the start)
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const title = (z) => z.px(90, 2, 85, 17).map((v) => (v ? 1 : 0)).join(""), knobs = (z) => z.px(0, 178, 240, 54).join(), knob = (z, k) => z.px(k * 60, 178, 60, 54).join(), roll = (z) => z.px(0, 37, 240, 74).join();
const leds = (z) => { let all = ~0; for (let i = 0; i < 12; i++) { z.render(1000); all &= z.leds(); } return all >>> 0; };
const fx = (z, f) => { z.X.web_buttons(1 << B.FX); z.render(1600); f(); z.X.web_buttons(0); z.render(1600); }, key = (z, k) => fx(z, () => z.keys(k));
const fxs = (z, k) => { z.tap(B.FX); z.shift(() => z.keys(k)); z.tap(B.FX); };
const start = (z) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t = z.now(); z.X.web_buttons(0); return t; };
const notes = (z, ch, secs = 4) => { const t0 = start(z); z.render(44100 * secs); z.tap(B.PLAY); z.render(4410); return ons(z.out, ch).filter((m) => m[0] < t0 + 44100 * secs - 7000).map((m) => m[2]); };
const ONE = oneGroup(F), plain = () => { const z = boot(F, ONE); z.go("TUPL"); for (let t = 0; t < 4; t++) { z.turn(E.K3, -40); if (t < 3) z.part(); } z.part(); z.tap(B.HOME); z.turn(E.K1, -9); z.turn(E.K2, 127); return z; }; // no figures; CH1 SEQ, 100 %
const cyc = (z, c, col, lv, len) => { z.tap(B.SEQ); z.turn(E.K1, c - (z.sel || 0)); z.sel = c; z.turn(E.K4, -16); z.turn(E.K4, len - 1); z.turn(E.K2, -16); z.turn(E.K2, col); z.turn(E.K3, -9); z.turn(E.K3, lv); z.tap(B.HOME); };
const vel = (z, secs = 8) => { const t0 = start(z); z.render(44100 * secs); z.tap(B.PLAY); z.render(4410); return ons(z.out, 0).map((m) => [m[0] - t0, m[3]]); };
{ // ? and rest
  const z = plain(); cyc(z, 0, 0, 0, 1); cyc(z, 2, 0, 5, 1); const v = vel(z), s = new Set(v.map((x) => x[1])); check(s.size === 5, `ACC ?: all five levels come (${[...s]})`);
  const same = (a, b) => a.map((x) => x[1]).join() === b.map((x) => x[1]).join(); check(same(vel(z), v), "from the start again: the same"); const y = boot(F, z.save()); check(same(vel(y), v), "saved");
  cyc(z, 2, 0, 6, 1); check(vel(z).length === 0, "ACC rest: silent"); cyc(z, 2, 0, 0, 2); cyc(z, 2, 1, 6, 2); const r = vel(z), g = r.slice(1).map((x, i) => Math.round((x[0] - r[i][0]) / 5512.5)); check(r.length > 10 && g.every((x) => x === 2), "a hit, a rest: every second step");
  const w = boot(F, z.save()); { const q = vel(w); check(Math.abs(q.length - r.length) < 2 && q.every((x, i) => i >= r.length || x[1] === r[i][1]), `saved, the rest too (${q.length}, ${r.length})`); }
  cyc(z, 2, 0, 0, 1); cyc(z, 0, 0, 5, 1); const d = vel(z, 20), h = new Set(d.slice(1).map((x, i) => Math.round((x[0] - d[i][0]) / 5512.5))); check([1, 2, 3, 4, 5].every((x) => h.has(x)) && h.size === 5, `DUR ?: ${[...h].sort()}`);
  const q = boot(F); q.tap(B.SEQ); q.turn(E.K3, 9); const a = knob(q, 2); q.turn(E.K1, 2); q.turn(E.K3, 9); check(knob(q, 2) !== a, "the rest is only ACC's");
}
{ // TOOLS
  const z = plain(); cyc(z, 0, 0, 0, 1); const was = notes(z, 0).slice(0, 12); z.tap(B.SEQ); z.tap(B.SEQ); const pat = title(z), r0 = roll(z); z.tap(B.SEQ); const t0 = roll(z), heard = () => { z.tap(B.HOME); const n = notes(z, 0); z.tap(B.SEQ); z.tap(B.SEQ); return n; }, open = () => z.tap(B.SEQ);
  z.turn(E.K1, 2); const rot = heard(); check(rot.slice(0, 12).join() === [...was.slice(10), ...was.slice(0, 10)].join(), `ROTATE +2: ${rot.slice(0, 5)}`); open(); z.turn(E.K1, -2); check(heard().slice(0, 12).join() === was.join(), "and -2: as it was");
  open(); const o = roll(z); check(o === t0, "the same picture"); z.turn(E.K1, 3); z.turn(E.K2, 5); z.turn(E.K3, 1); z.turn(E.K4, 1); check(roll(z) !== o, "all four"); z.turn(E.K4, -1); z.turn(E.K3, -1); z.turn(E.K2, -5); z.turn(E.K1, -3); check(roll(z) === o, "all turned back: the pattern that was");
  z.turn(E.K2, 5); check(heard().slice(0, 12).join() === was.map((n) => n + 5).join(), "PITCH +5"); open(); z.turn(E.K2, -5); z.turn(E.K4, 1); check(heard().slice(0, 12).join() === was.slice().reverse().join(), "REVERSE"); open(); z.turn(E.K4, 1); z.turn(E.K4, -1); z.turn(E.K4, 1);
  check(heard().slice(0, 12).join() === was.join(), "opened anew and REVERSE: forward again"); open(); z.turn(E.K3, 1); const sp = heard(); check(Math.abs(sp.length * 2 - was.length * 2.6) < 12 && sp.slice(0, 12).join() === was.join(), `SPREAD x2: the same notes, half as many (${sp.length})`); open(); z.turn(E.K3, 3); check(heard().slice(0, 12).join() === was.join(), "no further than 32 steps");
}
{ // its keys
  const z = plain(); cyc(z, 0, 0, 0, 1); const a = notes(z, 0), c = notes(z, 2); z.tap(B.SEQ); z.tap(B.SEQ); const len = knob(z, 3); z.turn(E.K2, -40); z.turn(E.K2, 2); z.tap(B.SEQ); z.keys(4); z.keys(0); z.sbtn(B.SEQ); z.part(2); check(knob(z, 3) === len, "A: into CH3, its length too"); z.tap(B.HOME); const n = notes(z, 2); check(n.join() !== c.join() && new Set(n.map((x) => x % 12)).size === new Set(a.map((x) => x % 12)).size, "CH3 plays CH1's notes");
  z.part(2); z.tap(B.SEQ); z.tap(B.SEQ); z.turn(E.K2, -40); z.turn(E.K2, 2); z.tap(B.SEQ); z.keys(7); z.sbtn(B.SEQ); check(knob(z, 3) !== len, "C: a rest in, a step longer"); z.tap(B.HOME); const i = notes(z, 0); check(i.slice(0, 11).join() === [...a.slice(0, 11)].join(), "the notes as they were, but for the gap"); z.tap(B.SEQ); z.tap(B.SEQ); z.tap(B.SEQ); z.keys(9); z.sbtn(B.SEQ); check(knob(z, 3) === len, "D: out again"); z.tap(B.HOME); check(notes(z, 0).join() === a.join(), "as before");
}
{ // PTRN's groups from any page
  const z = plain(); z.tap(B.LFO); const t = title(z); fxs(z, BB); check(title(z) === t, "FX, SEL + key B on LFO: LFO still"); z.tap(B.SEQ); z.tap(B.SEQ); z.keys(20); z.keys(21); const k = (go) => { key(z, go); z.tap(B.HOME); return notes(z, 0).join(); }, b = k(BB), a = k(A); check(a !== b && k(BB) === b, "keys A and B, FX held: the two groups");
  const s = k(CELL[2]); check(s === b, "an empty one: nothing"); key(z, A); z.tap(B.LFO); const t0 = start(z); z.render(20000); key(z, BB); z.render(BAR * 3 - (z.now() - t0)); z.tap(B.PLAY); z.tap(B.HOME); check(notes(z, 0).join() === b, "playing: it comes in too");
}
{ // a group's first step brings the cycles' first too
  const z = plain(); cyc(z, 0, 0, 0, 1); cyc(z, 2, 0, 0, 7); for (let i = 1; i < 7; i++) cyc(z, 2, i, 4, 7); fxs(z, BB); const t0 = start(z); z.render(20000); key(z, A); z.render(t0 + 2 * BAR - z.now()); z.tap(B.PLAY); const o = ons(z.out, 0, t0 + BAR - 300), lo = Math.min(...ons(z.out, 0).map((m) => m[3])), hi = Math.max(...ons(z.out, 0).map((m) => m[3])); check(o[0][3] === ons(z.out, 0)[0][3] && lo !== hi && Math.abs(o[0][0] - t0 - BAR) < 600, "PTRN at the bar: ACC from its first step");
  // TOP
  const y = boot(F, z.save()); y.tap(B.HOME); y.tap(B.HOME); const t1 = start(y); y.render(20000); key(y, TOP); y.render(t1 + 3 * BAR - y.now()); const f = ons(y.out, 0).filter((m) => m[0] < t1 + BAR / 2).slice(0, 7).map((m) => m.slice(2).join()), g = ons(y.out, 0, t1 + BAR - 300).slice(0, 7).map((m) => m.slice(2).join()); check(f.join() === g.join(), "TOP: at the bar all from the start"); 
}
{ // what HOLD was for: with TAKE at BAR, cells picked one after another come in together
  const z = boot(F); z.tap(B.HOME); const t0 = start(z); z.render(9000); z.keys(ROW.DENS); z.keys(CELL[1]); z.render(6000); const on = () => { let s = ""; for (const r of ["DENS", "ORDER"]) { z.keys(ROW[r]); const l = leds(z); s += "abcdef"[CELL.findIndex((k) => l >>> k & 1)] || "-"; } return s; }; z.keys(ROW.ORDER); z.keys(CELL[2]); check(on() === "aa", "TAKE BAR: two cells picked in a bar wait"); z.render(t0 + BAR + 3000 - z.now()); check(on() === "bc", "and come in with the next, both");
}
{ // UNDO
  const z = plain(), a = notes(z, 0).join(); z.go("SNAP"); z.keys(4); z.tap(B.HOME); const b = notes(z, 0).join(); key(z, UNDO); check(a !== b && notes(z, 0).join() === a, "UNDO: as before the snapshot"); key(z, UNDO); check(notes(z, 0).join() === b, "once more: the snapshot"); const y = boot(F), s = y.px().join(); key(y, UNDO); check(y.px().join() !== s, "no snapshot yet: it says so"); y.render(88200); check(y.px().join() === s, "and nothing else");
}
{ // TAP
  const z = boot(F); z.tap(B.GLO); const t = knob(z, 0); z.tap(B.FX); for (let i = 0; i < 4; i++) { z.X.web_keys(1 << TAP); z.render(2205); z.X.web_keys(0); z.render(29400 - 2205); } z.tap(B.FX); const k = knob(z, 0); z.tap(B.HOME); const o = (start(z), z.render(44100 * 3), ons(z.out, 3)), d = o.slice(1).map((m, i) => m[0] - o[i][0]).filter((x) => x > 1000); const m = Math.min(...d); check(k !== t && Math.abs(m / 7350 - Math.round(m / 7350)) < 0.05, `TAP, 667 ms apart: 90 BPM (${m} frames)`);
}
{ // the keys on HOME
  const z = plain(); cyc(z, 0, 0, 0, 1); const a = notes(z, 0), k = knob(z, 2), t0 = start(z); z.render(44100); z.keys(12); check(knob(z, 2) !== k, "playing, key F: it says so"); z.render(t0 + 44100 * 4 - z.now()); z.tap(B.PLAY); z.render(4410); check(knob(z, 2) === k, "stopped: gone"); const b = ons(z.out, 0).map((m) => m[2]), n = b.findIndex((x, i) => x !== a[i]); check(n > 4 && b.slice(n, n + 10).every((x, i) => x === a[n + i] + 5), `CH1 up 5 from there (${b.slice(n, n + 4)}), and it stays`); check(notes(z, 0).join() === a.join(), "the next start: as written");
  const y = boot(F); y.part(3); const q = notes(y, 3).join(); const t1 = start(y); y.render(4000); y.keys(12); y.out.splice(0, 0); y.render(t1 + 44100 * 4 - y.now()); y.tap(B.PLAY); check(ons(y.out, 3).filter((m) => m[0] > t1 + 12000).every((m) => m[2] < 48), "the drums are not moved");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
