// what N plays from a store: for each memory (or those given) 6 s of notes, [ms, channel, note, velocity]
const { boot, B, ROW, CELL, K } = require("./panel.js");
exports.played = (file, saved, secs = 6) => { const z = boot(file, saved), r = [];
  for (let m = 0; m < 8; m++) { z.X.web_midi_in(0xc0, m, 0); z.render(8820); z.out.length = 0; const t0 = z.now(); z.tap(B.PLAY); z.render(44100 * secs); z.tap(B.PLAY); z.render(8820);
    r.push(z.out.filter((o) => (o[1] & 0xf0) === 0x90 && o[3]).map((o) => [o[0] - t0, o[1] & 15, o[2], o[3]])); }
  return r; };
// and with VAR's cells b c d (DENS ORDER TRANS) called, for memories 3 6 8; at: up to 0.11, the key of DENS a (then pause was the last key but one)
exports.called = (file, saved, at) => [2, 5, 7].map((m) => { const z = boot(file, saved); z.X.web_midi_in(0xc0, m, 0); z.render(8820);
  if (at === undefined) { for (const [r, c] of [["DENS", 1], ["ORDER", 2], ["TRANS", 3]]) { z.keys(ROW[r]); z.keys(CELL[c]); } z.shift(() => z.keys(K.PAUSE)); }
  else { z.tap(B.HOME); z.keys(at + 1); z.keys(at + 8); z.keys(at + 15); z.keys(25); }
  z.render(4410); z.out.length = 0; const t0 = z.now(); z.tap(B.PLAY); z.render(44100 * 6); return z.out.filter((o) => (o[1] & 0xf0) === 0x90 && o[3]).map((o) => [o[0] - t0, o[1] & 15, o[2], o[3]]); });
