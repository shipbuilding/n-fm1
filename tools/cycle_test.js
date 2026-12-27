// CYCLE: four parts after M. Memory 1 as up to N 0.11: 1 a figure of 12 notes (SEQ), 2 bass (DUR 2 1 1, ART 55 % / legato, ACC 127 88 108),
// 3 the figure a note short, 4 drums (SEQ, 16 steps). Each part on its MIDI channel.
//   node cycle_test.js firmware.wasm
const { bootCH } = require("./panel.js");
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const STEP = 11025; // 1/8 at 120 BPM
const B = { SEL: 3, OCTUP: 1, HOME: 8, PLAY: 12, REC: 13, SEQ: 11 };
function boot() {
  const z = bootCH(process.argv[2]);
  z.go("TUPL"); z.turn(4, -40); z.tap(B.HOME); // MKV: CHANCE 0, part 1 its own steps alone
  return z;
}
const ons = (out, ch) => out.filter((m) => m[1] === (0x90 | ch) && m[3] > 0);
const offs = (out, ch) => out.filter((m) => m[1] === (0x80 | ch) || (m[1] === (0x90 | ch) && m[3] === 0));
const near = (x, y, tol = 300) => Math.abs(x - y) <= tol;
{
  const { render, tap, out } = boot();
  tap(B.PLAY); render(STEP * 48); tap(B.PLAY);
  const n = [0, 1, 2, 3].map((c) => ons(out, c).length);
  check(n.every((x) => x > 0), `memory 1: all four parts play, on channels 1-4 (${n.join(" / ")} notes)`);
  const FIG = [60, 67, 65, 70, 63, 67, 72, 65, 70, 62, 67, 74], lead = new Set(FIG);
  check(ons(out, 0).every((m) => lead.has(m[2])), "part 1: only its pattern's notes");
  // the bass: DUR 2 1 1 (in 1/8), ACC 127 88 108, both 3 long: in step
  const b = ons(out, 1), g = b.slice(1).map((m, i) => Math.round((m[0] - b[i][0]) / STEP));
  check(g.slice(0, 9).join() === "2,1,1,2,1,1,2,1,1", `part 2: DUR cycles 2 1 1 (${g.slice(0, 9).join(" ")})`);
  const v = b.map((m) => m[3]).slice(0, 6);
  check(v.join() === "127,88,108,127,88,108", `part 2: ACC cycles 127 88 108 (${v.join(" ")})`);
  // ART 2 4: 55 %, then legato (its note off only at the next note)
  const f = offs(out, 1);
  const gate0 = f[0][0] - b[0][0];
  check(near(gate0, STEP * 2 * 141 / 256, 400), `part 2: ART 55 % of its 2/8 step (${gate0} frames)`);
  const gate1 = f[1][0] - b[1][0];
  check(near(gate1, STEP, 400), `part 2: ART legato: off at the next note (${gate1} frames)`);
  // phase: part 1 the figure of 12 notes, part 3 its first 11, both at 1/16
  const p1 = ons(out, 0).map((m) => m[2]), p3 = ons(out, 2).map((m) => m[2]);
  check(p1.length > 90 && p1.every((n, i) => n === FIG[i % 12]) && p3.every((n, i) => n === FIG[i % 11]), `phase: part 1 repeats after 12 notes, part 3 after 11 (${p1.length} / ${p3.length} notes)`);
  const c4 = ons(out, 3).length;
  const h4 = ons(out, 3), st = h4.map((m) => (m[0] - h4[0][0]) / (STEP / 2)), bar = (n) => h4.filter((m, i) => Math.round(st[i]) >> 4 === n).map((m) => (Math.round((m[0] - h4[0][0]) / (STEP / 2)) & 15) + ":" + m[2]).join(" ");
  check(st.every((x) => Math.abs(x - Math.round(x)) < 0.05) && h4.every((m) => m[2] >= 36 && m[2] < 48) && [1, 2, 3, 4].every((n) => bar(n) === bar(0)), `part 4: drums on the 1/16 grid, the same bar again (${c4} hits)`);
}
{ // REC on part 2: C, E, then G+B together, SEL a rest; then it plays only those
  const { X, render, tap, out } = boot();
  X.web_buttons(1 << B.SEL); render(2205); X.web_buttons((1 << B.SEL) | (1 << B.OCTUP)); render(2205); X.web_buttons(0); render(4410);
  tap(B.REC);
  const key = (mask) => { X.web_keys(mask); render(4410); X.web_keys(0); render(4410); };
  key(1 << 7); key(1 << 11); key((1 << 14) | (1 << 18)); tap(B.SEL); tap(B.REC);
  out.length = 0;
  tap(B.PLAY); render(STEP * 40); tap(B.PLAY);
  const n2 = ons(out, 1), set = new Set(n2.map((m) => m[2]));
  check(n2.length > 0 && [...set].every((x) => [60, 64, 67, 71].includes(x)), `REC: part 2 plays C E G B only (${[...set].join(" ")})`);
  const by = new Map();
  for (const m of n2) by.set(m[0], (by.get(m[0]) || 0) + 1);
  check([...by.values()].some((k) => k === 2), "REC: G and B together, a chord");
  check(ons(out, 0).length > 0, "the other parts play on");
  // SHIFT + REC: empty
  X.web_buttons(1 << B.SEL); render(2205); X.web_buttons((1 << B.SEL) | (1 << B.REC)); render(2205); X.web_buttons(0); render(2205); tap(9); render(44100 * 1.5); // it asks: SAVE, yes
  out.length = 0;
  tap(B.PLAY); render(STEP * 16); tap(B.PLAY);
  check(ons(out, 1).length === 0 && ons(out, 0).length > 0, "SHIFT + REC: part 2 empty, silent");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
