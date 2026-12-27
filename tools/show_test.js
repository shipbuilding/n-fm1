// N 0.9: AUTO, SHUF, SWING (GLOBAL; with TUPLET), the factory's pattern groups, and stores of 0.8 and before.
//   node show_test.js firmware.wasm
const fs = require("fs"), { bootCH: boot, boot: factory, ons, old13, oneGroup, B, E, ROW, CELL } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], BAR = 88200, S16 = 5512.5, ONE = oneGroup(F), AT = 12040, PAS = 1096, NOTE = 1960, OLD = __dirname + "/../build/old/n-0.8.wasm"; // places in the store
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const J = JSON.stringify, knob = (z, k) => z.px(k * 60, 178, 60, 54).join(), mid = (z) => z.px(0, 37, 240, 140).join(), field = (z) => z.px(4, 36, 137, 141).join();
const leds = (z) => { let all = ~0; for (let i = 0; i < 12; i++) { z.render(1000); all &= z.leds(); } return all >>> 0; };
const key = (z, k) => { z.X.web_buttons(1 << B.FX); z.render(1600); z.keys(k); z.X.web_buttons(0); z.render(1600); };
const start = (z) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t = z.now(); z.X.web_buttons(0); return t; };
const home = (z) => { z.tap(B.EDIT); z.tap(B.HOME); };
const tool = (z, b, n) => z.go(["", "COND"][n]);
const play = (z, ch, secs = 6) => { home(z); const t0 = start(z); z.render(44100 * secs); z.tap(B.PLAY); z.render(4410); return ons(z.out, ch).filter((m) => m[0] < t0 + 44100 * secs - 7000).map((m) => [m[0] - t0, m[2], m[3]]); };
const nofig = (s) => { const z = boot(F, s || ONE); z.go("TUPL"); for (let t = 0; t < 4; t++) { z.turn(E.K3, -40); z.part(); } home(z); return z; };
const swing = (z, n) => { home(z); z.tap(B.GLO); z.turn(E.K3, n); };
const pitch = (a) => a.map((x) => x[1]).join(), near = (a, b, tol = 300) => Math.abs(a - b) < tol;
const alike = (a, b) => a.length > 5 && Math.abs(a.length - b.length) < 2 && a.slice(0, b.length).every((m, i) => m[1] === b[i][1] && m[2] === b[i][2] && near(m[0], b[i][0], 520)); // (when PLAY falls in a block of 256 moves it)
{ // AUTO
  const z = boot(F); tool(z, B.ARP, 1); const title = z.px(90, 2, 85, 17).join(); z.tap(B.HOME); z.tap(B.ARP); check(z.px(90, 2, 85, 17).join() === title, "COND has AUTO; HOME and in again");
  z.turn(E.K3, -9); z.turn(E.K4, 1); const f = field(z); z.render(BAR); check(field(z) === f, "stopped: X-Y stays"); start(z); const seen = new Set(); for (let i = 0; i < 24; i++) { z.render(22050); seen.add(field(z)); } check(seen.size > 10, `playing: it moves (${seen.size} pictures)`);
  z.tap(B.PLAY); const s = z.save(); check(((s[AT] | s[AT + 1] << 8) >> 15) === 1 && s[AT] % 64 === 33, "saved: on, RANGE X 33"); const y = boot(F, s); start(y); const h = new Set(); y.tap(B.ARP); for (let i = 0; i < 8; i++) { y.render(22050); h.add(field(y)); } check(h.size > 3, "and it goes from there");
  // inside its range: read X, Y from saves
  const xy = (r, n) => { const q = boot(F); tool(q, B.ARP, 1); q.turn(E.K1, -63); q.turn(E.K1, r); q.turn(E.K2, -63); q.turn(E.K3, -9); q.turn(E.K4, 1); const a = []; for (let i = 0; i < n; i++) { start(q); q.render(30000 + i * 22050); q.tap(B.PLAY); a.push(q.save()); } return a; };
  const w = xy(6, 12), diff = []; for (let i = 0; i < w[0].length; i++) if (w.some((x) => x[i] !== w[0][i])) diff.push(i); const off = diff.filter((i) => w.every((x) => x[i] >= 58 && x[i] <= 70)); check(off.length >= 1 && diff.length === 1, `RANGE X 6, Y 0: X alone moves, inside 58..70 (${w.map((x) => x[diff[0]])})`);
const u = factory(F, old13()); start(u); const uv = new Set(); for (let i = 0; i < 8; i++) { u.render(BAR); uv.add(u.px(191, 23, 47, 47).join()); } check(uv.size > 4, `memory 1's demo: X-Y wanders by itself (${uv.size} pictures of 8)`);
}
{ // SHUF
  const z = nofig(); z.tap(B.SEQ); z.turn(E.K4, -16); z.turn(E.K3, -5); home(z); z.turn(E.K1, -9); const seq = pitch(play(z, 0)).split(",").slice(0, 12); z.turn(E.K1, 9); const a = pitch(play(z, 0)).split(","); check(a.slice(0, 12).join() === a.slice(12, 24).join() && a.slice(0, 12).join() === a.slice(24, 36).join(), `SHUF: the same order each round (${a.slice(0, 12)})`);
  check(a.slice(0, 12).sort().join() === seq.slice().sort().join() && a.slice(0, 12).join() !== seq.join(), "SEQ's notes, each once"); const y = boot(F, z.save()); check(pitch(play(y, 0)) === pitch(play(z, 0)), "saved with its draw");
  z.sbtn(B.PLAY); const b = pitch(play(z, 0)); check(b !== pitch(play(y, 0)), "SEED: another"); check(pitch(play(boot(F, z.save()), 0)) === b, "saved too");
  const d = nofig(); d.part(3); d.turn(E.K1, -9); const at = (z) => [...new Set(play(z, 3, 8).map((m) => Math.round(m[0] / S16) % 16))].sort((x, y) => x - y).join(), t = at(d), n0 = pitch(play(d, 3)); d.turn(E.K1, 9); check(at(d) === t && pitch(play(d, 3)) !== n0, `drums: the hits where they were (${t}), others there`);
  const c = nofig(); c.tap(B.HOME); c.keys(ROW.ORDER); const k = []; for (let i = 0; i < 8; i++) { k.push(c.px(0, 215, 60, 25).join()); c.turn(E.K1, 1); } check(new Set(k).size === 7, "VAR's ORDER cells have it"); check(pitch(play(c, 0)) === pitch(play(boot(F, c.save()), 0)), "saved in the cell");
  const f = boot(F, ONE); f.turn(E.K1, 9); f.turn(E.K2, 90); f.go("TUPL"); f.turn(E.K3, 40); f.turn(E.K4, 40); const g = play(f, 0, 8); check(g.length > 20 && g.every((m) => seq.includes(String(m[1]))), "with TUPLET always on: notes of the pattern");
}
{ // SWING without figures: all four parts
  const base = nofig(), b0 = [0, 1, 2, 3].map((t) => play(base, t)); swing(base, 5); swing(base, -5); check([0, 1, 2, 3].every((t) => alike(play(base, t), b0[t])), "turned and back at 50: the same");
  const sw = (n) => { const z = nofig(); swing(z, n); return z; }, a = play(sw(16), 0); const o = a.slice(0, 40).map((m, i) => m[0] - b0[0][i][0]), av = (k) => o.filter((d, i) => (i & 1) === k).reduce((x, y) => x + y) / 20; check(o.every((d, i) => near(d, i & 1 ? S16 * 2 * 0.16 : 0, 520)) && near(av(1) - av(0), S16 * 0.32, 60) && pitch(a).slice(0, 90) === pitch(b0[0]).slice(0, 90), `SWING 66 %: every second 1/16 late by ${Math.round(av(1) - av(0))} frames (${Math.round(S16 * 0.32)}), the same notes`);
  for (const t of [1, 2, 3]) { const x = play(sw(16), t), n = Math.min(x.length, b0[t].length, 30), d = x.slice(0, n).map((m, i) => m[0] - b0[t][i][0]); check(n > 5 && pitch(x).split(",").slice(0, n).join() === pitch(b0[t]).split(",").slice(0, n).join() && d.every((v) => v > -400 && v < 4500), `CH${t + 1}: the same notes, none early (late by up to ${Math.max(...d)})`); }
  const z = sw(16), k = knob(z, 2), s = z.save(); check([0, 1, 2, 3].every((t) => s[AT + 16 + 72 + 16 + t * 2] === 16 && s[AT + 16 + 72 + 16 + t * 2 + 1] === 0), "saved with the memory"); const y = boot(F, s); y.tap(B.GLO); check(knob(y, 2) === k && alike(play(y, 0), a), "and there again"); y.X.web_midi_in(0xc0, 1, 0); y.render(8820); y.tap(B.GLO); const f = boot(F); f.tap(B.GLO); check(knob(y, 2) === knob(f, 2), "another memory: its own, 50");
  y.X.web_midi_in(0xc0, 0, 0); y.render(8820); y.sbtn(B.SAVE); y.tap(B.SAVE); y.render(70000); home(y); y.tap(B.GLO); check(knob(y, 2) === knob(f, 2), "FACTORY: 50"); y.turn(E.K3, 99); const m = knob(y, 2); y.turn(E.K3, 1); check(knob(y, 2) === m, "75 is the end");
}
{ // with TUPLET: figures even
  const mk = (sw, rate = 0) => { const z = boot(F, ONE); z.turn(E.K1, -9); if (rate) z.turn(E.K4, rate); z.go("TUPL"); z.turn(E.K2, -9); z.turn(E.K3, 40); z.turn(E.K4, 40); swing(z, sw); return z; }, a = play(mk(0), 0), T = 22050 * 2 / 3;
  check(a.length > 12 && a.every((m, i) => near(m[0] - a[0][0], i * T, 400)), "3:2 all the time: even"); const b = play(mk(20), 0); check(alike(b.map((m) => [m[0], m[1], 0]), a.map((m) => [m[0], m[1], 0])), "SWING: a figure's hits stay even, the same notes");
  const half = (s, r) => { const z = mk(s, r); z.go("TUPL"); z.turn(E.K3, -15); z.turn(E.K4, -15); return play(z, 0, 20); }, n0 = half(0), n1 = half(20), min = (x) => Math.min(...x.slice(1).map((m, i) => m[0] - x[i][0])); check(Math.abs(n1.length - n0.length) <= n0.length * 0.05 + 3 && min(n1) > 1000, `half the time: as many notes (${n0.length}, ${n1.length}), no two on top of each other (${min(n1)})`);
  for (const r of [-5, -1, 1, 2]) { const x = half(25, r); if (min(x) < 800 || x.length < 10) check(false, `TIME ${r}: ${min(x)} ${x.length}`); } check(true, "at the other TIMEs too");
}
{ // the factory's groups
  const lens = [...factory(F).save().slice(11584, 11584 + 192)]; check(lens.every((n) => n > 0), "eight memories: every part has a pattern in a..f"); let used = [];
  for (let m = 0; m < 8; m++) { const z = factory(F); z.X.web_midi_in(0xc0, m, 0); z.render(8820); const g = []; for (let c = 0; c < 6; c++) { key(z, CELL[c]); const r = [0, 1, 2, 3].map((t) => play(z, t, 4)); g.push(J(r.map((x) => x.map((n) => n.slice(1))))); if (r.some((x) => x.some((n) => n[1] < 24 || n[1] > 103))) check(false, `memory ${m + 1} ${"abcdef"[c]}: a note far off`); if (r.filter((x) => x.length).length < 3) check(false, `memory ${m + 1} ${"abcdef"[c]}: thin (${r.map((x) => x.length)})`); } check(new Set(g).size === 6, `memory ${m + 1}: six different`); }
  for (let m = 0; m < 8; m++) { const z = factory(F); z.X.web_midi_in(0xc0, m, 0); z.render(8820); const st = z.save(); const off = NOTE + m * 516; let e = 516; while (e && !st[off + e - 1]) e--; used.push(e); }
  check(used.every((n) => n <= 516), `notes used, of 516: ${used}`);
  const z = factory(F); z.shift(() => 0); z.keys(ROW.DENS); z.keys(CELL[2]); z.turn(E.K1, -9); z.sbtn(B.SAVE); z.tap(B.SAVE); z.render(70000); home(z); const p = pitch(play(z, 0, 5.5)); check(p === pitch(play(factory(F), 0, 5.5)), "FACTORY: a"); z.keys(ROW.PTRN); key(z, CELL[1]); const q = factory(F); play(q, 0, 5.5); key(q, CELL[1]); check(pitch(play(z, 0)) === pitch(play(q, 0)), "and its b");
}
{ // stores of before: a memory never touched gets them, one that was changed does not
  for (const v of ["0.8", "0.7", "0.4"]) { const s = boot(F, new Uint8Array(fs.readFileSync(__dirname + `/fixtures/n-${v}.store`))).save(), n = (m) => s.slice(11584 + m * 24 + 4, 11584 + m * 24 + 24).filter((x) => x).length; check([0, 1, 3, 4, 6].every((m) => n(m) === 20) && [2, 5, 7].every((m) => n(m) <= 4), `${v}: 1 2 4 5 7 have b..f, the edited 3 6 8 what they had`); }
  const old = new Uint8Array(fs.readFileSync(__dirname + "/fixtures/n-0.8.store")), P = old.slice(), pas = PAS + 2 * 4 * 27; if (fs.existsSync(OLD)) { P[pas] = 127; check(J(played(F, P, 3)[2]) === J(played(OLD, P, 3)[2]) , "an old ORDER at 127: DRNK still, not SHUF"); }
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
