// N's PAT page: the keys, SEL, the knobs, REC there; what it plays.
//   node pat_test.js firmware.wasm
const { bootCH: boot, ons, B, E } = require("./panel.js");
const F = process.argv[2];
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const plain = () => { const z = boot(F); z.go("TUPL"); z.turn(E.K3, -40); z.tap(B.HOME); return z; }; // CH1, no figures
const pat = (z) => { z.tap(B.SEQ); z.tap(B.SEQ); };
// what the part plays in one round: "60 62+65 -", a step 5512.5 frames
const seq = (z, steps, ch = 0) => { z.out.length = 0; const t0 = z.now(); z.tap(B.PLAY); z.render(5512 * (steps + 4)); z.tap(B.PLAY); z.render(4410);
  const o = ons(z.out, ch), a = []; if (!o.length) return ""; const s0 = z.first ?? 0;
  const at = Math.min(...ons(z.out, z.ref ?? ch).map((m) => m[0]));
  for (let s = 0; s < steps; s++) { const n = o.filter((m) => Math.abs(m[0] - at - s * 5512.5) < 1200).map((m) => m[2]).sort((x, y) => x - y); a.push(n.length ? n.join("+") : "-"); }
  return a.join(" "); };
const blank = (z) => { z.sbtn(B.REC); z.tap(B.SAVE); z.render(66150); };
{
  const z = plain(); pat(z); blank(z);
  z.keys(0); z.keys(2); z.keys(4, 7, 11); z.tap(B.SEL); z.keys(5);
  // factory CH1: TRANS 0, octave 4; DUR may vary, so make every step the shortest
  z.tap(B.SEQ);
  const s = seq(z, 5); check(s.split(" ")[0] === "53", `an empty pattern filled: ${s}`);
  z.go("PAT"); z.keys(12);
  check(ons((z.out.length = 0, z.tap(B.PLAY), z.render(88200), z.tap(B.PLAY), z.out), 0).some((m) => m[2] === 65), "and a sixth step after it");
}
// CH1 with DUR all 1: its cycle length 1, level 1
const even = (z) => { z.tap(B.SEQ); z.turn(E.K4, -16); z.turn(E.K3, -5); z.tap(B.SEQ); };
{
  const z = plain(); even(z); blank(z);
  z.keys(0); z.keys(2); z.keys(4, 7, 11); z.tap(B.SEL); z.keys(5);
  check(seq(z, 6) === "53 55 57+60+64 - 58 53", `C, D, a chord, SEL, a key: ${seq(z, 6)}`);
  z.turn(E.K2, -40); z.turn(E.K3, 3); check(seq(z, 5) === "56 55 57+60+64 - 58", "NOTE +3 on step 1");
  z.turn(E.K2, 2); z.turn(E.K3, -2); check(seq(z, 5) === "56 55 55+58+62 - 58", "NOTE -2 on the chord: its shape stays");
  z.turn(E.K2, 1); z.turn(E.K3, 5); check(seq(z, 5) === "56 55 55+58+62 - 58", "NOTE on a rest: nothing");
  z.turn(E.K4, -3); check(seq(z, 4) === "56 55 56 55", "LENGTH 2"); z.turn(E.K4, 3); check(seq(z, 5) === "56 55 55+58+62 - 58", "LENGTH 5 again: the notes are back");
  z.turn(E.K2, -40); z.turn(E.K2, 4); z.keys(9); z.keys(9); check(seq(z, 5) === "62 55 55+58+62 - 62", "the last step, then the first: it comes round");
  z.shift(() => z.keys(1)); check(seq(z, 5) === "62 55 55+58+62 - 62", "SEL + a key that is no group: nothing (0.23), no rest either"); z.keys(1); check(seq(z, 5) === "62 54 55+58+62 - 62", "without SEL: the note");
  z.tap(B.SEL); check(seq(z, 5) === "62 54 - - 62", "SEL on a step with notes: a rest");
  z.turn(E.K2, -40); z.X.web_keys(1); z.render(4410); z.X.web_keys(1 | 16); z.render(4410); z.X.web_keys(16); z.render(4410); z.X.web_keys(16 | 64); z.render(4410); z.X.web_keys(0); z.render(4410);
  z.keys(3); check(seq(z, 5) === "53+57+59 56 - - 62", "keys one after another, one always held: one chord");
  const saved = z.save(), y = boot(F, saved); check(seq(y, 5) === "53+57+59 56 - - 62", "saved, and there again");
  z.tap(B.SAVE); const w = z.px(0, 37, 240, 110).join(); z.keys(5); check(z.px(0, 37, 240, 110).join() === w, "under a dialog the keys leave it"); z.tap(B.SEL);
  check(seq(z, 5) === "53+57+59 56 - - 62", "and the pattern too");
}
{ // REC on PAT stays on PAT; elsewhere it goes HOME
  const z = plain(); even(z); const t = z.px(90, 2, 80, 17).join();
  z.tap(B.REC); check(z.px(90, 2, 80, 17).join() === t, "REC on PAT stays there");
  z.keys(0); z.keys(7); z.tap(B.SEL); z.keys(9); z.tap(B.REC); check(seq(z, 4) === "53 60 - 62", `REC on PAT: ${seq(z, 4)}`);
  z.go("CYC"); z.tap(B.REC); check(z.px(90, 2, 80, 17).join() !== t, "REC on CYC goes HOME");
}
{ // 32 steps and round; the drums
  const z = plain(); even(z); blank(z); for (let i = 0; i < 33; i++) z.keys(i % 12);
  check(seq(z, 32).startsWith("61 54 55") && seq(z, 32).split(" ")[31] === "60", "32 steps, the 33rd key is step 1 again");
  z.part(3); z.keys(7); const a = z.px(0, 37, 32, 110); z.turn(E.K1, 5); check(a.join() === z.px(0, 37, 32, 110).join(), "DRUMS: all twelve there, SCROLL does nothing");
}
{ // the playing step moves on the roll; HOME is untouched by the keys
  const z = plain(); pat(z); z.tap(B.PLAY); const f = new Set(); for (let i = 0; i < 20; i++) { z.render(2756); f.add(z.px(34, 38, 192, 100).join()); } check(f.size > 5, `playing: ${f.size} pictures`);
  z.keys(20); z.render(2756); z.tap(B.PLAY); z.tap(B.HOME); const s = seq(z, 6); z.keys(3); check(seq(z, 6) === s, "on HOME the keys leave the pattern");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
