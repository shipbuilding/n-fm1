// N's panel: the header, the tabs' pages, SEL as SHIFT and as a rest, REC, the dialogs.
//   node ui_test.js firmware.wasm
const { bootCH: boot, ons, B, E } = require("./panel.js");
const F = process.argv[2];
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const title = (z) => z.px(90, 2, 80, 17).map((v) => (v ? 1 : 0)).join("");
const seq = (z) => { z.out.length = 0; z.tap(B.PLAY); z.render(44100 * 4); z.tap(B.PLAY); z.render(4410); return ons(z.out, 0).map((m) => m[2]).join(" "); };
const quiet = (z) => { z.go("TUPL"); z.turn(E.K3, -40); z.tap(B.HOME); return z; }; // CH1: no figures
{ // each tab's button goes round its pages
  const z = boot(F), home = title(z), names = new Set([home]);
  for (const [b, n] of [[B.EDIT, 3], [B.ENV, 1], [B.LFO, 2], [B.GLO, 2], [B.ARP, 3], [B.SEQ, 4]]) {
    z.tap(b); const first = title(z), own = new Set([first]);
    for (let i = 1; i < n; i++) { z.tap(b); own.add(title(z)); }
    z.tap(b); check(own.size === n && title(z) === first, `button ${b}: ${n} page(s), and round to the first`); const all = [...own]; let back = 1; for (let i = n - 1; i >= 0; i--) { z.sbtn(b); back &= title(z) === all[i]; } check(back, "SEL + it: the one before, and round");
    own.forEach((t) => names.add(t)); z.tap(B.HOME);
    if (title(z) !== home) check(false, "HOME goes home");
  }
  check(names.size === 16, `every page with a name of its own (${names.size})`);
}
{ // the CH boxes: the panel's lit in its colour; on SNAP all four
  const z = boot(F), box = () => [0, 1, 2, 3].map((t) => z.fb()[4 * 240 + 4 + t * 21]);
  const a = box(); z.part(); const b = box(); z.go("SNAP"); const c = box();
  check(a[0] !== b[0] && a[1] !== b[1] && b[0] === b[2] && new Set(c).size === 4 && c[1] === b[1], "CH boxes: one lit, SEL + OCT moves it, SNAP lights all, each its own colour");
}
{ // SEL: a rest only by itself
  const z = quiet(boot(F));
  z.tap(B.REC); z.keys(7); z.tap(B.SEL); z.keys(9);
  z.sbtn(B.OCTUP); z.sbtn(B.OCTDN); // to CH2 and back: recording ends, no rest left behind
  z.out.length = 0; z.tap(B.PLAY); z.render(11025 * 12); z.tap(B.PLAY);
  const o = ons(z.out, 0), g = o.slice(2, 8).map((m, i) => Math.round((m[0] - o[i + 1][0]) / 5512.5));
  check(o.slice(0, 4).map((m) => m[2]).join() === "60,62,60,62" && g.join() === "1,2,1,2,1,2", `REC C, SEL, D, then SEL + OCT: three steps, one rest (${g})`);
}
{ // SEL held for a fine turn while recording: no rest
  const z = quiet(boot(F)); z.tap(B.REC); z.keys(7); z.shift(() => z.turn(E.K3, 0) || z.turn(E.K2, 1)); z.keys(9); z.tap(B.REC);
  const s = z.fb().slice(0); z.out.length = 0; z.tap(B.PLAY); z.render(11025 * 6); z.tap(B.PLAY);
  const o = ons(z.out, 0), g = o.slice(2, 6).map((m, i) => Math.round((m[0] - o[i + 1][0]) / 5512.5));
  check(g.every((x) => x === 1), `SEL + a knob while recording: no rest (${g})`);
}
{ // REC twice: nothing lost; REC and a note: the old one goes
  const z = quiet(boot(F)), was = seq(z);
  z.tap(B.REC); z.tap(B.REC); check(seq(z) === was, "REC, REC: the pattern as it was");
  z.tap(B.REC); check(seq(z) === was, "REC, then PLAY: it plays on until a note comes"); z.keys(12); z.tap(B.REC);
  check(new Set(seq(z).split(" ")).size === 1, "REC and one note: only that note");
}
{ // SEL + REC asks
  const z = quiet(boot(F)), was = seq(z);
  z.sbtn(B.REC); z.tap(B.SEL); check(seq(z) === was, "SEL + REC, SEL: no, all there");
  z.sbtn(B.REC); z.tap(B.SAVE); z.render(66150); check(seq(z) === "", "SEL + REC, SAVE: empty");
}
{ // under a dialog the pages stay; the output level still shows
  const z = boot(F), t = title(z); z.tap(B.SAVE);
  for (const b of [B.SEQ, B.EDIT, B.GLO, B.ARP]) z.tap(b);
  check(title(z) === t, "under the SAVE dialog the page buttons do nothing"); z.tap(B.SEL); z.tap(B.SEQ);
  check(title(z) !== t, "after NO they work again");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
