// N 0.12: VAR, the main screen: the row and its cells, the knobs a part each, X-Y, mutes, snapshots, || a row, VAR MOVES; and
// memory 1's demo.   node main_test.js firmware.wasm
const { boot, old1, old13, ons, isMain, B, E, ROW, CELL, MUTE, SNAP, K } = require("./panel.js");
const F = process.argv[2], BAR = 88200, KN = [E.K1, E.K2, E.K3, E.K4], ROWS = ["PTRN", "DENS", "ORDER", "TRANS", "TUPL"];
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const title = (z) => z.px(90, 2, 86, 18).join(), knob = (z, k) => z.px(k * 60, 215, 60, 25).join(), knobs = (z) => [0, 1, 2, 3].map((k) => knob(z, k)), line = (z) => z.px(0, 198, 240, 16).join();
const rowPx = (z, r) => z.px(51, 24 + ROWS.indexOf(r) * 35, 138, 31).join(), xy = (z) => z.px(191, 23, 47, 47).join(), box = (z, t) => z.px(3 + t * 34, 2, 32, 18).join();
const lit = (z) => { let a = ~0; for (let i = 0; i < 7; i++) { z.render(1000); a &= z.leds(); } return a >>> 0; }, on = (z, r) => { z.keys(ROW[r]); const l = lit(z); return "abcdef"[CELL.findIndex((k) => l >>> k & 1)] || "-"; };
const start = (z) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t = z.now(); z.X.web_buttons(0); return t; };
const notes = (z, ch, secs = 4) => { start(z); z.render(44100 * secs); z.tap(B.PLAY); z.render(4410); return ons(z.out, ch).map((m) => m[2] + ":" + m[3]).join(" "); };
const m1 = () => boot(F, old1()); // VAR, on 0.11's memory 1, whose rows stay
{ // where one is
  const z = boot(F); check(isMain(z), "the start: VAR"); const p = [title(z)]; for (let i = 0; i < 2; i++) { z.tap(B.HOME); p.push(title(z)); check(!isMain(z), ["HOME: VAR MOVES", "again: CH"][i]); } z.tap(B.HOME); check(isMain(z) && new Set(p).size === 3, "HOME: VAR again");
  for (const b of ["EDIT", "ENV", "LFO", "GLO", "ARP", "SEQ"]) { z.tap(B[b]); const was = isMain(z); z.tap(B.HOME); if (was || !isMain(z)) check(false, `${b}, HOME`); } check(isMain(z), "from every page HOME is VAR");
  const n = z.px().join(); z.shift((s) => { z.X.web_buttons(s | 1 << B.EDIT); z.render(1600); z.X.web_buttons(s); }); const t = p[1]; check(!isMain(z) && title(z) !== t, "SEL + EDIT is EDIT's page before, nothing of its own"); z.tap(B.HOME); check(isMain(z), "HOME: back"); z.tap(B.FX); check(title(z) !== t && !isMain(z), "FX: KEYS"); z.tap(B.FX); check(isMain(z), "and closed");
}
{ // a row's key: a..f and the knobs are its
  const z = m1(), seen = new Set(); for (const r of ROWS) { z.keys(ROW[r]); seen.add(line(z)); check((lit(z) >>> ROW[r] & 1) === 1 && ROWS.filter((q) => lit(z) >>> ROW[q] & 1).length === 1, `${r}: its light, alone`); } check(seen.size === 5, "five names over the knobs");
  z.keys(ROW.TRANS); z.out.length = 0; for (let c = 0; c < 6; c++) { z.keys(CELL[c]); if (on(z, "TRANS") !== "abcdef"[c]) check(false, `TRANS ${c}`); } check(["DENS", "ORDER", "TUPL"].every((r) => on(z, r) === "a") && on(z, "TRANS") === "f", "TRANS a..f: that row alone moves"); check(!z.out.length, "no key plays a note");
}
{ // KNOB1-4: the row's number of CH1-4, at once, and into the cell that is on
  for (const [r, n] of [["DENS", -30], ["ORDER", 2], ["TRANS", 4], ["TUPL", 9]]) for (const t of [0, 2]) {
    const z = m1(); z.keys(ROW[r]); const a = knobs(z), p = ROWS.map((q) => rowPx(z, q)); z.turn(KN[t], n); const b = knobs(z), q = ROWS.map((x) => rowPx(z, x));
    check(b.every((v, i) => (v !== a[i]) === (i === t)) && q.every((v, i) => (v !== p[i]) === (ROWS[i] === r && r !== "ORDER")), `${r}, KNOB${t + 1}: CH${t + 1}'s number, and ${r === "ORDER" ? "no cell (N 1.0)" : "that row's cell"}`);
    z.keys(CELL[1]); const c = knobs(z).join(); z.keys(CELL[0]); check(knobs(z).join() === b.join() && c !== b.join(), "b and back: it is in a");
  }
  const z = m1(), base = notes(z, 1).split(" "); z.keys(ROW.TRANS); z.turn(E.K2, 1); z.render(44100); z.turn(E.K2, 1); z.render(44100); z.turn(E.K2, 1); const up = notes(z, 1).split(" "); check(up.length > 4 && up.every((v, i) => +v.split(":")[0] === +base[i].split(":")[0] + 3), `TRANS, KNOB2 three detents: CH2 up 3 (${up.slice(0, 4)})`);
  const y = boot(F, z.save()); y.keys(ROW.TRANS); check(knob(y, 1) === knob(z, 1), "saved"); z.turn(E.K1, 99); const e = knob(z, 0); z.turn(E.K1, 9); check(knob(z, 0) === e, "TRANS ends at +24");
  const x = m1(); x.keys(ROW.TUPL); const rt = () => x.px(77, 198, 40, 16).join(), r0 = rt(); x.shift(() => x.turn(E.K2, 3)); check(rt() !== r0, "TUPL, SEL + KNOB2: RATIO");
  const l = m1(), s0 = l.save(); l.turn(E.K3, -10); const s1 = l.save(); let d = 0; s1.forEach((v, i) => (d += v !== s0[i])); check(d === 1, "PTRN, KNOB3: CH3's level (a byte of the store)");
}
{ // SELECT, ALGORITHM: X, Y; on the sound's pages the engine and the chord
  const z = m1(), a = xy(z); z.turn(E.SELECT, 5); const b = xy(z); z.turn(E.ALGO, 5); check(a !== b && xy(z) !== b, "SELECT: X, ALGORITHM: Y"); z.tap(B.HOME); z.turn(E.SELECT, 0); z.tap(B.EDIT); z.tap(B.HOME); check(isMain(z) || (z.tap(B.HOME), isMain(z)), "VAR"); const c = xy(z);
  z.tap(B.EDIT); const h = z.px(3, 22, 150, 14).join(); z.X.web_encoder(E.SELECT, 1); z.render(4410); check(z.px(3, 22, 150, 14).join() !== h, "on OSC SELECT is the engine"); z.tap(B.HOME); if (!isMain(z)) z.tap(B.HOME); check(xy(z) === c, "and X stays");
}
{ // mutes, snapshots, empty cells
  const z = m1(), b = [0, 1, 2, 3].map((t) => box(z, t)); z.keys(MUTE[2]); check(box(z, 2) !== b[2] && box(z, 0) === b[0], "A: CH3 off, its box says so"); check(notes(z, 2) === "" && notes(z, 0) !== "", "and it is"); z.keys(MUTE[2]); check(notes(z, 2) !== "", "again: on");
  z.keys(ROW.DENS); z.keys(CELL[3]); z.keys(ROW.TRANS); z.keys(CELL[1]); const k = knobs(z).join(); z.shift(() => z.keys(SNAP[4])); z.keys(CELL[0]); check(knobs(z).join() !== k, "(moved on)"); z.keys(SNAP[4]); check(knobs(z).join() === k, "SEL + SNAP 5, later SNAP 5: as it was"); z.keys(K.UNDO); check(knobs(z).join() !== k, "UNDO: before it");
  z.render(88200); const w = z.px().join(); z.keys(SNAP[5]); check(line(z) !== "" && z.px().join() !== w, "an empty snapshot: it says so"); z.render(88200); check(z.px().join() === w, "and nothing else");
  z.keys(ROW.PTRN); const e = require("./panel.js").oneGroup(F), y = boot(F, e); y.keys(CELL[2]); y.render(88200); check(on(y, "PTRN") === "a", "an empty cell: nothing"); y.shift(() => y.keys(CELL[2])); check(on(y, "PTRN") === "c", "SEL fills it");
}
{ // > || ? are the row's; with SEL all rows'
  const z = m1(), all = () => ROWS.slice(1).map((r) => on(z, r)).join(""); z.keys(ROW.ORDER); z.keys(K.ON); check(all() === "abaa", `>: ORDER alone (${all()})`); z.keys(ROW.DENS); z.keys(K.LOT); const d = all(); check(d[0] !== "a" && d.slice(1) === "baa", `?: DENS alone (${d})`); z.shift(() => z.keys(K.ON)); const e = all(); check([...e].every((c, i) => c !== d[i]), `SEL + >: all (${e})`);
  const y = m1(); for (const n of [2, 3]) { y.go("MOVE"); y.turn(E.K1, -9); y.turn(E.K1, n - 1); y.turn(E.K3, 1); y.go("VAR"); } // DENS, ORDER: each bar
  y.keys(ROW.ORDER); y.keys(K.PAUSE); check((lit(y) >>> K.PAUSE & 1) === 1, "||: ORDER rests, its light"); y.keys(ROW.DENS); check((lit(y) >>> K.PAUSE & 1) === 0, "DENS does not"); const t0 = start(y); y.render(t0 + 2 * BAR + 9000 - y.now()); check(on(y, "DENS") === "c" && on(y, "ORDER") === "a", "two bars on: DENS at c, ORDER at a");
}
{ // the keys on the pages that are no part's; and where they are notes
  const z = m1(); for (const b of ["ARP", "GLO"]) { z.tap(B[b]); z.out.length = 0; z.keys(ROW.DENS); z.keys(CELL[2]); check(!z.out.length, `${b}: no note`); z.tap(B.HOME); check(on(z, "DENS") === "c", "but DENS c"); z.keys(CELL[0]); }
  z.tap(B.EDIT); z.keys(12); check(ons(z.out, 0).length === 1, "OSC: a note"); z.go("CH"); z.out.length = 0; z.keys(12); check(ons(z.out, 0).length === 1, "CH: a note");
}
{ // memory 1's demo as in 0.12 and 0.13 (this N's: demo_test.js): it goes on changing, inside what it is made of
  const z = boot(F, old13()), t0 = start(z), cells = new Set(), bars = Array.from({ length: 48 }, () => []); for (let b = 0; b < 48; b += 4) { z.render(t0 + b * BAR + 20000 - z.now()); cells.add(z.px(51, 24, 138, 145).map((v) => (v === 0xffff ? 1 : 0)).join("")); } z.render(t0 + 48 * BAR - z.now());
  for (const m of z.out) if ((m[1] & 0xf0) === 0x90 && m[3]) { const b = Math.floor((m[0] - t0 - 60) / BAR); if (b < 48) bars[b].push([m[1] & 15, m[2], Math.round((m[0] - t0) % BAR / 1837)].join()); }
  check(new Set(bars.map((b) => b.join("|"))).size === 48, "48 bars, none like another"); check(cells.size >= 11, `its rows move by themselves (${cells.size} settings in 12 fours)`);
  const n = [0, 1, 2, 3].map((t) => ons(z.out, t).length); check(n.every((x) => x > 100), `all four parts play (${n})`); check(ons(z.out, 3).every((m) => m[2] >= 24 && m[2] < 60), "CH4 the drums");
  const y = boot(F, old13()), a = notes(boot(F, old13()), 0, 8); check(notes(y, 0, 8) === a, "from the start each time the same way");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
