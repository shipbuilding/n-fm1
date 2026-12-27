// N's pattern groups: VAR's PTRN, called and filled on VAR and KEYS (the row PTRN, a..f), edited on PAT (SEL + SELECT: another group than the one heard).
//   node ptrn_test.js firmware.wasm
const fs = require("fs"), { bootCH: boot, boot: factory, ons, oneGroup, B, E, ROW, CELL: G, K: DO } = require("./panel.js");
const F = process.argv[2], K = [E.K1, E.K2, E.K3, E.K4], P = "PTRN", BAR = 88200;
const ONE = oneGroup(F);
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const full = () => new Uint8Array(fs.readFileSync(__dirname + "/fixtures/n-0.7.store")); // its memory 8: 512 notes
const title = (z) => z.px(90, 2, 85, 17).map((v) => (v ? 1 : 0)).join(""), knobs = (z) => z.px(0, 178, 240, 54).join(), knob = (z, k) => z.px(k * 60, 178, 60, 54).join(), mid = (z) => z.px(0, 37, 240, 110).join();
const leds = (z) => { let all = ~0; for (let i = 0; i < 12; i++) { z.render(1000); all &= z.leds(); } return all >>> 0; };
const on = (z, r) => { z.tap(B.FX); z.keys(ROW[r]); const a = leds(z); z.tap(B.FX); let s = ""; for (let c = 0; c < 6; c++) if (a >>> G[c] & 1) s += "abcdef"[c]; return s; };
const pt = (z, c) => { z.X.web_buttons(1 << B.FX); z.render(1600); z.keys(ROW.PTRN); z.keys(G[c]); z.X.web_buttons(0); z.render(1600); }, pts = (z, c) => { z.tap(B.FX); z.keys(ROW.PTRN); z.shift(() => z.keys(G[c])); z.tap(B.FX); }; // a group called; the one on kept in c
const patp = (z, c) => { home(z); z.tap(B.SEQ); z.tap(B.SEQ); z.shift(() => { z.turn(E.SELECT, -9); z.turn(E.SELECT, c); }); }; // PAT on group c, heard or not
const every = (z, n) => { z.go("MOVE"); z.turn(E.K1, -9); z.turn(E.K3, n); z.go("VAR"); }; // PTRN by itself
const vari = (s, m) => { const z = boot(F, s || ONE); if (m) { z.X.web_midi_in(0xc0, m, 0); z.render(8820); } z.tap(B.HOME); return z; };
const home = (z) => { z.tap(B.EDIT); z.tap(B.HOME); }, toVar = (z) => { home(z); z.tap(B.HOME); };
const notes = (z, ch = -1, secs = 6) => { z.out.length = 0; const t0 = z.now(); z.tap(B.PLAY); z.render(44100 * secs); z.tap(B.PLAY); z.render(4410); return z.out.filter((m) => (m[1] & 0xf0) === 0x90 && m[3] && (ch < 0 || (m[1] & 15) === ch) && m[0] < t0 + 44100 * secs - 7000).map((m, i, o) => [Math.round((m[0] - o[0][0]) / 256 + 0.3), m[1] & 15, m[2], m[3]].join()).join(" "); };
const wait = (z) => z.render(70000); // a message goes
{ // SEL + key: the group on into b, which plays on; PAT then changes b, not a
  const z = vari(), was = notes(vari()); check(on(z, P) === "a", "a memory begins with one group, a"); pt(z, 1); check(on(z, P) === "a", "an empty cell's key: nothing");
  pts(z, 1); check(on(z, P) === "b" && notes(z) === was, "SEL + key: the same patterns in b, and b is on");
  z.tap(B.SEQ); z.tap(B.SEQ); const t = title(z); for (let i = 0; i < 8; i++) z.keys(i); const b = notes(z); check(b !== was, "PAT and its keys: b is another pattern");
  toVar(z); pt(z, 0); check(on(z, P) === "a" && notes(z) === was, "a: as it was"); z.tap(B.SEQ); z.tap(B.SEQ); check(title(z) !== t, "PAT says which"); toVar(z);
  pt(z, 1); check(notes(z) === b, "b: as it was made"); const s = z.save(), y = vari(s); check(on(y, P) === "b" && notes(y) === b && (pt(y, 0), notes(y)) === was, `saved, both, and that b is on (${s.length} bytes)`);
  y.X.web_midi_in(0xc0, 3, 0); y.render(8820); check(on(y, P) === "a", "another memory: its own"); 
  y.X.web_midi_in(0xc0, 0, 0); y.render(8820); y.sbtn(B.SAVE); y.tap(B.SAVE); wait(y); const n1 = notes(factory(F)); check(on(y, P) === "a" && notes(y) === n1 && (pt(y, 1), on(y, P)) === "b" && notes(y) !== n1, "the factory's memory: a, and its own b");
}
{ // playing: at the bar, from its first step; the other rows' moves do not start it again
  const mk = () => { const z = vari(); z.keys(ROW.DENS); z.keys(G[5]); z.tap(B.HOME); z.turn(E.K1, -9); toVar(z); return z; }; // CH1: SEQ, every step
  const z = mk(); pts(z, 1); z.tap(B.SEQ); z.tap(B.SEQ); z.sbtn(B.REC); z.tap(B.SAVE); wait(z); for (const k of [24, 0, 2, 4, 5, 7, 9]) z.keys(k); toVar(z); pt(z, 0);
  z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t0 = z.now(); z.X.web_buttons(0); z.render(20000); pt(z, 1); z.render(4000); check(on(z, P) === "a", "a key while playing: it waits"); z.render(t0 + 3 * BAR - z.now());
  const o = ons(z.out, 0, t0 + BAR - 300), hi = Math.max(...o.map((m) => m[2])); check(o.length > 4 && o[0][2] === hi && o[0][0] - t0 < BAR + 6000, `then at the bar, from step 1: ${o.slice(0, 6).map((m) => m[2])}`); check(on(z, P) === "b", "its light");
}
{ // by itself: PTRN each bar, there and back between the two
  const z = vari(); pts(z, 1); pt(z, 0); every(z, 1); let s = ""; z.X.web_buttons(1 << B.PLAY); z.render(16); const t0 = z.now(); z.X.web_buttons(0);
  for (let b = 0; b < 5; b++) { z.render(t0 + b * BAR + 9000 - z.now()); s += on(z, P); } check(s === "ababa", `ROW PTRN, EVERY 1 bar: ${s} (empty cells passed over)`);
}
{ // PAT with a group that is not heard
  const z = vari(), was = notes(vari()); pts(z, 1); pt(z, 0); patp(z, 1); check(on(z, P) === "a", "PAT, SEL + SELECT: b picked, a plays");
  const v = knob(z, 1); z.turn(E.K4, -2); check(notes(z) === was, "its LENGTH: nothing of it heard");
  const t = title(z), y = boot(F); y.tap(B.SEQ); y.tap(B.SEQ); check(t !== title(y) && z.px(3, 22, 110, 14).some((c) => c === 0xfee7 || (c >> 11 === 31 && (c & 31) === 7)), "PATTERN B, EDIT");
  z.keys(12); z.keys(14); check(notes(z) === was, "its keys: still nothing heard"); z.tap(B.REC); z.keys(3); z.keys(5); z.tap(B.REC); check(notes(z) === was, "nor REC there");
  toVar(z); pt(z, 1); const b = notes(z, 0); check(on(z, P) === "b" && b !== was && new Set(b.split(" ").map((n) => n.split(",")[2])).size <= 3, "b called: the two notes recorded"); z.tap(B.SEQ); z.tap(B.SEQ); toVar(z); pt(z, 0); z.tap(B.SEQ); z.tap(B.SEQ); check(title(z) === title(y), "PAT by SEQ alone: the one playing");
  const e = vari(); patp(e, 2); toVar(e); pt(e, 2); check(on(e, P) === "a", "an empty cell only looked at stays empty"); patp(e, 2); e.keys(0); toVar(e); pt(e, 2); check(on(e, P) === "c" && notes(e, 1) === "" && notes(e, 0) !== "", "one note put in: a group of its own, the other parts empty");
}
{ // REC stays in the group it began in
  const z = vari(); pts(z, 1); pt(z, 0); every(z, 1); home(z); z.tap(B.SEQ); z.tap(B.SEQ); z.tap(B.PLAY); z.render(4000); z.tap(B.REC); const t = title(z); z.keys(0); z.render(BAR); check(title(z) === t, "recording, VAR moves on: PAT stays"); z.keys(12); z.tap(B.REC); z.tap(B.PLAY); z.render(4410);
  toVar(z); z.shift(() => z.keys(DO.PAUSE)); pt(z, 0); const a = new Set(notes(z, 0).split(" ").map((n) => n.split(",")[2])).size; pt(z, 1); check(a === 2 && notes(z, 0) === notes(vari(), 0), "both notes in a, b as it was");
}
{ // full: 516
  const s = full(), z = vari(s, 7), was = notes(z), row = () => z.px(0, 62, 240, 18).join(), isFull = (z) => { z.tap(B.FX); z.keys(ROW.PTRN); const r = row(); z.shift(() => z.keys(G[1])); const m = row() !== r; wait(z); z.tap(B.FX); return m; };
  check(isFull(z), "512 notes, SEL + key: FULL"); check(on(z, P) === "a" && notes(z) === was && (pt(z, 1), on(z, P)) === "a", "and nothing is changed");
  // room for 4: into an empty group, one note at a time
  patp(z, 1); for (let i = 0; i < 4; i++) z.keys(i); const k = knobs(z); z.keys(9); check(knobs(z) === k, "four more notes go in, the fifth does not"); wait(z); z.keys(9); wait(z); check(knobs(z) === k, "however often");
  z.tap(B.SEL); wait(z); check(knobs(z) === k, "nor a rest"); z.turn(E.K4, 3); wait(z); check(knobs(z) === k, "nor by LENGTH");
  z.tap(B.REC); for (let i = 0; i < 4; i++) z.keys(12 + i); const n = title(z); z.keys(20); wait(z); z.keys(21); z.tap(B.HOME); const f = z.save(), len = Array.from(f.slice(11584 + 7 * 24, 11584 + 8 * 24)); check(len.slice(0, 5).join() === "32,32,32,32,4" && len.slice(5).every((x) => !x), `REC: over at the fourth (${len.slice(0, 8)})`);
  const y = vari(f, 7); check(on(y, P) === "a" && notes(y) === was, "saved full: a plays as before"); pt(y, 1); check(new Set(notes(y, 0).split(" ").map((x) => x.split(",")[2])).size === 4, "and b its four notes");
  y.sbtn(B.REC); y.tap(B.SAVE); wait(y); toVar(y); pt(y, 0); y.tap(B.SEQ); y.tap(B.SEQ); y.sbtn(B.REC); y.tap(B.SAVE); wait(y); y.keys(5); y.keys(6); check(notes(y, 0) !== "", "a pattern emptied: room again");
}
{ // snapshots have their group; one from before leaves it
  const z = vari(); pts(z, 1); z.tap(B.SEQ); z.tap(B.SEQ); for (let i = 0; i < 6; i++) z.keys(i + 12); toVar(z); const b = notes(z); z.go("SNAP"); z.shift(() => z.keys(9)); toVar(z); pt(z, 0); check(notes(z) !== b, "a on");
  z.go("SNAP"); z.keys(9); toVar(z); check(on(z, P) === "b" && notes(z) === b, "the snapshot: b, as it was set"); z.go("SNAP"); z.keys(0); toVar(z); check(on(z, P) === "b", "a factory snapshot: the group stays");
  const y = vari(z.save()); pt(y, 0); y.go("SNAP"); y.keys(9); toVar(y); check(on(y, P) === "b", "saved with it");
}
{ // VAR's OCT does nothing; all rows on
  const y = vari(), n = notes(vari()), v = y.px().join(); y.tap(B.OCTUP); y.tap(B.OCTDN); y.tap(B.OCTUP); check(y.px().join() === v && notes(y) === n, "VAR, OCT: nothing");
  y.shift(() => y.keys(DO.ON)); check(["DENS", "ORDER", "TRANS", "TUPL"].every((r) => on(y, r) === "b") && on(y, P) === "a", "on: every row (PTRN has one group)");
}
{ // PTRN's route, on KEYS: a held 0.3 s, then c b
  const z = vari(); pts(z, 1); pt(z, 0); pts(z, 2); pt(z, 0); z.tap(B.FX); z.keys(ROW.PTRN); z.X.web_keys(1 << G[0]); z.render(20000); for (const c of [2, 1, 3]) { z.X.web_keys(1 << G[0] | 1 << G[c]); z.render(1600); z.X.web_keys(1 << G[0]); z.render(1600); } z.X.web_keys(0); z.render(1600); z.tap(B.FX);
  const s = (y) => { let r = ""; for (let i = 0; i < 4; i++) { on(y, P); y.shift(() => y.keys(DO.ON)); r += on(y, P); } return r; }; const r = s(z); check(r === "cbac" || r === "acba", `a held, c, b (d is empty): the route a c b (${r})`); pt(z, 0); const y = vari(z.save()); check(s(y) === "cbac", "saved");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
