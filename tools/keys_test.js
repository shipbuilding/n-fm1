// N's KEYS (FX held or tapped): the same keyboard as on VAR; mutes and levels; and how far the knobs go a detent.
//   node keys_test.js firmware.wasm
const { bootCH: boot, boot: plain, ons, B, E, ROW, CELL, MUTE: M, SNAP, K: DO } = require("./panel.js");
const F = process.argv[2], K = [E.K1, E.K2, E.K3, E.K4];
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const title = (z) => z.px(90, 2, 80, 17).map((v) => (v ? 1 : 0)).join(""), knob = (z, k) => z.px(k * 60, 178, 60, 54).join();
const rms = (z, secs) => { let e = 0, n = 0; for (let d = 0; d < 44100 * secs; d += 64) { z.X.web_render(64); const L = new Float32Array(z.X.memory.buffer, z.X.web_out_l(), 64); for (const v of L) { e += v * v; n++; } } return Math.sqrt(e / n); };
const tap = (z) => z.tap(B.FX), hold = (z, f) => { z.X.web_buttons(1 << B.FX); z.render(1600); f(); z.X.web_buttons(0); z.render(1600); };
const only = (z, t) => { tap(z); for (let i = 0; i < 4; i++) if (i !== t) z.keys(M[i]); };
const store = (z) => Buffer.from(new Uint8Array(z.X.memory.buffer, z.X.web_store(), z.X.web_store_len()));
{ // held, tapped
  const z = boot(F), all = () => z.px(0, 37, 240, 203).join(), home = title(z); z.X.web_buttons(1 << B.FX); z.render(1600); const k = title(z); check(k !== home, "FX held: KEYS");
  z.render(44100); z.X.web_buttons(0); z.render(1600); check(title(z) === home, "held long, nothing done: back"); tap(z); check(title(z) === k, "tapped: it stays"); tap(z); check(title(z) === home, "FX again: closed");
  tap(z); z.tap(B.LFO); const l = title(z), y = boot(F); y.tap(B.LFO); check(l === title(y), "a page's button closes it"); hold(z, () => {}); z.tap(B.FX); check(title(z) === l, "and back to that page");
  z.tap(B.SAVE); const d = all(); z.tap(B.FX); check(all() === d, "a dialog up: FX does nothing"); z.tap(B.SEL); check(title(z) === l, "NO: the page");
  tap(z); z.tap(B.SAVE); z.tap(B.SEL); check(title(z) === l, "SAVE from KEYS: over the page, which is back after it");
}
{ // FX + a page's button, SEL + HOME: the page before
  for (const n of ["HOME", "EDIT", "LFO", "ARP", "SEQ"]) { const y = boot(F), a = boot(F); if (n !== "HOME") y.tap(B[n]); else y.tap(B.HOME);  a.X.web_buttons(1 << B.FX); a.render(1600); a.X.web_buttons((1 << B.FX) | (1 << B[n])); a.render(2205); a.X.web_buttons(1 << B.FX); a.render(2205); a.X.web_buttons(0); a.render(2205); check(title(a) === title(y), `FX + ${n}: its first page`); }
  const z = plain(F), h = title(z); z.sbtn(B.HOME); const ch = title(z); z.sbtn(B.HOME); const mv = title(z); check(new Set([h, ch, mv]).size === 3, "SEL + HOME on VAR: CH, then VAR MOVES"); z.sbtn(B.HOME); check(title(z) === h, "and VAR"); z.tap(B.HOME); check(title(z) === mv, "HOME: VAR MOVES"); z.tap(B.HOME); check(title(z) === ch, "again: CH");
}
{ // no notes from the keys; the same key does on VAR and on KEYS what it says; a seed
  const z = boot(F); z.out.length = 0; hold(z, () => { for (let k = 0; k < 27; k++) if (k !== DO.TOP) z.keys(k); }); check([0, 1, 2, 3].every((t) => ons(z.out, t).length === 0), "stopped: no key sounds");
  const v = (go) => { const x = plain(F); x.tap(B.LFO); go(x); x.render(88200); x.tap(B.HOME); return x.px(0, 0, 240, 200).join(); }, h = (...k) => v((x) => hold(x, () => k.forEach((i) => x.keys(i)))), o = (...k) => v((x) => { x.tap(B.HOME); k.forEach((i) => x.keys(i)); x.render(4410); x.tap(B.LFO); }), none = o();
  for (const [n, ...k] of [["a mute", M[2]], ["a row", ROW.TRANS], ["DENS c", ROW.DENS, CELL[2]], ["its pause", ROW.DENS, DO.PAUSE], ["on", ROW.ORDER, DO.ON], ["SNAP 2", SNAP[1]]]) { const a = h(...k); check(a === o(...k) && a !== none, `${n}: FX + the key as on VAR`); }
  const seq = (go) => { const x = boot(F); x.turn(E.K1, 3); go(x); x.out.length = 0; x.tap(B.PLAY); x.render(44100 * 4); return ons(x.out, 0).map((m) => m[2]).join(); };
  check(seq((x) => x.sbtn(B.PLAY)) !== seq(() => {}), "SEL + PLAY: another seed");
}
{ // recording goes on, without the panel's keys
  const len = (go) => { const x = boot(F); x.tap(B.REC); x.keys(0); x.keys(2); go(x); x.keys(4); x.tap(B.REC); x.tap(B.SEQ); x.tap(B.SEQ); return knob(x, 3); };
  check(len(() => {}) === len((x) => hold(x, () => { x.keys(2); x.keys(3); x.keys(2); })), "FX + keys while recording: not in the pattern");
  const x = boot(F); x.X.web_keys(1 << 7); x.render(4410); x.out.length = 0; hold(x, () => { x.X.web_keys(0); x.render(1600); }); check(x.out.some((m) => (m[1] & 0xf0) === 0x80), "a note held from before ends when its key is let go");
}
{ // muted: silent, no notes out, and the others the same notes as without
  const a = boot(F), b = boot(F); tap(a); tap(b); b.keys(M[1]); check(b.px(0, 37, 60, 27).join() === a.px(0, 37, 60, 27).join() && b.px(60, 37, 60, 27).join() !== a.px(60, 37, 60, 27).join(), "key G: CH2's number is dim, CH1's is not");
  for (const z of [a, b]) { z.out.length = 0; z.tap(B.PLAY); z.render(44100 * 6); }
  const n = (z, t) => ons(z.out, t).map((m) => m[2]).join(); check(n(a, 1).length > 0 && n(b, 1) === "", "CH2 muted: no notes out"); check([0, 2, 3].every((t) => n(a, t) === n(b, t)), "the others as before");
  const at = b.now(); b.keys(M[1]); b.render(44100 * 4); a.keys(); a.render(44100 * 4); const l = (z) => ons(z.out, 1).filter((m) => m[0] > at + 8000).map((m) => m[2]).join(); check(l(b).length > 0 && l(a).startsWith(l(b).slice(0, 12)), "unmuted: it is where it would have been");
}
{ // all muted: nothing at all
  const z = boot(F); tap(z); M.forEach((k) => z.keys(k)); z.tap(B.PLAY); z.render(44100); const r = rms(z, 3); check(r === 0, `all four muted: silence (${r})`);
}
{ // the level of each part alone
  for (let t = 0; t < 4; t++) {
    const r = [0, -30, 27, -127].map((d) => { const z = boot(F); only(z, t); z.shift(() => z.turn(K[t], d)); z.tap(B.PLAY); z.render(22050); return rms(z, 6); }), db = (x) => 20 * Math.log10(x / r[0]);
    check(Math.abs(db(r[1]) + 6.2) < 1 && db(r[2]) > 1.5 && db(r[2]) < 4.7 && r[3] === 0, `CH${t + 1}: level 70 ${db(r[1]).toFixed(1)} dB, 127 +${db(r[2]).toFixed(1)} dB, 0 silent`);
  }
}
{ // SAVE keeps the levels and not the mutes; nothing else in the store moves
  const z = boot(F), s0 = z.save(), y = boot(F, s0); tap(y); y.keys(M[0]); const s1 = y.save(); check(Buffer.compare(Buffer.from(s0), Buffer.from(s1)) === 0, "a mute is not in the store");
  tap(y); y.shift(() => y.turn(E.K3, -40)); const lv = (z) => z.px(120, 37, 60, 27).join(), k = lv(y), s2 = y.save(); let d = 0; s2.forEach((v, i) => (d += v !== s1[i])); check(d === 1 && s2.length === s1.length, `a level: ${d} byte of ${s2.length}`);
  const x = boot(F, s2); tap(x); check(lv(x) === k, "and back after a restart");
}
{ // a click: a mute in the middle of a note is no step
  const z = boot(F); only(z, 1); z.tap(B.PLAY); z.render(44100); let top = 0, was = null; z.X.web_keys(1 << M[1]);
  for (let d = 0; d < 6000; d += 64) { z.X.web_render(64); for (const v of new Float32Array(z.X.memory.buffer, z.X.web_out_l(), 64)) { if (was !== null) top = Math.max(top, Math.abs(v - was)); was = v; } }
  check(top < 0.1, `muting: no jump (${top.toFixed(3)})`);
}
{ // the knobs: a detent a choice
  const count = (go, k, turns) => { const z = boot(F); go(z); z.turn(K[k], -127); const s = new Set([knob(z, k)]); for (let i = 0; i < turns; i++) { z.render(22050); z.turn(K[k], 1); s.add(knob(z, k)); } return s.size; };
  const home = () => {}, glo = (z) => z.tap(B.GLO), lfo = (z) => z.tap(B.LFO), lfo2 = (z) => { z.tap(B.LFO); z.tap(B.LFO); };
  for (const [n, go, k, c] of [["ORDER", home, 0, 6], ["TIME", home, 3, 6], ["SYNC", glo, 1, 3], ["TARGET", lfo, 2, 4], ["SHAPE", lfo2, 0, 7], ["KEYSYNC", lfo2, 1, 2], ["INVERT", (z) => { z.tap(B.EDIT); z.tap(B.EDIT); }, 0, 4]]) check(count(go, k, c - 1) === c, `${n}: ${c} choices in ${c - 1} detents`);
}
{ // TEMPO: fast, slow, and the way back
  const at = (gap, n) => { const z = boot(F); z.tap(B.GLO); z.turn(E.K1, -127); z.render(44100); let i = 0; z.X.web_encoder(E.K1, 1); z.render(gap); for (i = 1; i < n; i++) { z.X.web_encoder(E.K1, 1); z.render(gap); } z.save(); return store(z); };
  const base = at(44100, 0 + 1), v = (b) => { for (let i = 0; i < b.length; i++) if (b[i] !== base[i]) return require("./panel.js").bpmOf(b[i]) - 40; return 1; };
  const r = [22050, 6600, 2200, 880].map((g) => v(at(g, 11))); console.log("     TEMPO, BPM over 40, after 11 detents 500, 150, 50, 20 ms apart:", r.join(" ")); check(r[0] === 11 && r[1] > 18 && r[2] > 36 && r[3] > 70, "the faster the further");
  const z = boot(F); z.turn(E.K3, 60); const m = knob(z, 2); z.turn(E.K3, 60); check(knob(z, 2) === m, "TRANS stops at +24"); z.turn(E.K3, -1); check(knob(z, 2) !== m, "and one back is one back");
}
{ // OUTPUT: only there, and kept; FX does nothing
  const mode = (z) => (z.render(44100 * 3), z.X.web_store_len() > 0 ? store(z)[5] : 0), z = boot(F); z.tap(B.FX); z.tap(B.FX); check(mode(z) === 0, "FX: the output as it was");
  z.tap(B.GLO); z.turn(E.K4, 1); check(mode(z) === 1, "GLO, KNOB4: MOD"); z.turn(E.K4, 3); check(mode(z) === 1, "on: MOD still"); z.render(44100 * 3);
  const y = boot(F, store(z)); check(mode(y) === 1, "kept"); y.tap(B.GLO); y.turn(E.K4, -1); check(mode(y) === 0, "back: LINE");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
