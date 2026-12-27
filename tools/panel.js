// The emulator's panel for tests and screenshots: const P = require("./panel.js"); const z = P.boot(file, saved)
const fs = require("fs"), zlib = require("zlib");
const B = { OCTDN: 0, OCTUP: 1, FX: 2, SEL: 3, ENV: 4, LFO: 5, EDIT: 6, GLO: 7, HOME: 8, SAVE: 9, ARP: 10, SEQ: 11, PLAY: 12, REC: 13 };
const E = { SELECT: 0, ALGO: 1, K1: 2, K2: 3, K3: 4, K4: 5, PRESETS: 6 };
const PAGES = { HOME: ["VAR", "MOVE", "CH"], EDIT: ["OSC", "VOICE", "MTX"], ENV: ["ENV"], LFO: ["LFO", "LFO2"], GLO: ["GLO", "RANGE"], ARP: ["COND", "MAP", "SNAP"], SEQ: ["CYC", "PAT", "TOOLS", "TUPL"] };
const W = 240, mods = {};
function boot(file, saved) {
  const mod = mods[file] || (mods[file] = new WebAssembly.Module(fs.readFileSync(file)));
  const X = new WebAssembly.Instance(mod, {}).exports, out = [];
  let t = 0;
  const z = { X, out, now: () => t };
  z.render = (n) => { for (let d = 0; d < n; d += 16) { X.web_render(16); t += 16; for (let v; (v = X.web_midi_out()) >= 0;) out.push([t, v & 255, (v >> 8) & 127, (v >> 16) & 127]); } };
  z.tap = (b) => { X.web_buttons(1 << b); z.render(1600); X.web_buttons(0); z.render(1600); };
  z.turn = (e, n) => { X.web_encoder(e, n); z.render(1600); };
  z.keys = (...k) => { X.web_keys(k.reduce((m, i) => m | 1 << i, 0)); z.render(1600); X.web_keys(0); z.render(1600); };
  z.shift = (f) => { X.web_buttons(1 << B.SEL); z.render(1600); f(1 << B.SEL); X.web_buttons(0); z.render(1600); };
  z.sbtn = (b) => z.shift((s) => { X.web_buttons(s | 1 << b); z.render(1600); X.web_buttons(s); z.render(800); }); // SEL + a button
  // N 0.16: a page by its name: its tab's button, once for the first, twice for the second .. (from another tab's page)
  z.go = (p) => { const b = Object.keys(PAGES).find((k) => PAGES[k].includes(p)), t = z.rawtap || z.tap; t(b === "ENV" ? B.LFO : B.ENV); for (let i = 0; i <= PAGES[b].indexOf(p); i++) t(B[b]); };
  z.part = (n = 1) => { for (let i = 0; i < n; i++) z.sbtn(B.OCTUP); };
  z.cc = (c, v) => { X.web_midi_in(0xb0, c, v); z.render(441); };
  z.save = () => { z.tap(B.SAVE); z.tap(B.SAVE); z.render(44100 * 3); return new Uint8Array(X.memory.buffer, X.web_store(), X.web_store_len()).slice(); };
  z.fb = () => { const f = new Uint16Array(X.memory.buffer, X.web_fb(), W * W); return Array.from(f, (v) => ((v >> 8) & 255) | ((v & 255) << 8)); };
  z.px = (x0 = 0, y0 = 0, w = W, h = W) => { const f = z.fb(), a = []; for (let y = y0; y < y0 + h; y++) for (let x = x0; x < x0 + w; x++) a.push(f[y * W + x]); return a; };
  z.leds = () => X.web_led_keys() >>> 0;
  if (saved) { new Uint8Array(X.memory.buffer, X.web_store(), saved.length).set(saved); X.web_store_set_len(saved.length); }
  X.web_boot(); z.render(44100 * 2.7);
  return z;
}
const ons = (o, ch, from = 0, to = 1e15) => o.filter((m) => m[1] === (0x90 | ch) && m[3] > 0 && m[0] >= from && m[0] < to);
const T = []; for (let n = 0; n < 256; n++) { let c = n; for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1; T[n] = c >>> 0; }
const crc = (b) => { let c = ~0; for (const x of b) c = T[(c ^ x) & 255] ^ (c >>> 8); return ~c >>> 0; };
const chunk = (t, d) => { const l = Buffer.alloc(4); l.writeUInt32BE(d.length); const td = Buffer.concat([Buffer.from(t), d]); const c = Buffer.alloc(4); c.writeUInt32BE(crc(td)); return Buffer.concat([l, td, c]); };
// screens (z.fb()) side by side, cols a row, each pixel k x k
function sheet(file, list, cols = 4, k = 1) {
  const g = 8, rows = Math.ceil(list.length / cols), w = (cols * (W + g) - g) * k, h = (rows * (W + g) - g) * k, raw = Buffer.alloc(h * (1 + w * 3), 70);
  for (let y = 0; y < h; y++) raw[y * (1 + w * 3)] = 0;
  list.forEach((f, n) => { const ox = (n % cols) * (W + g) * k, oy = Math.floor(n / cols) * (W + g) * k;
    for (let y = 0; y < W * k; y++) for (let x = 0; x < W * k; x++) { const v = f[Math.floor(y / k) * W + Math.floor(x / k)], o = (oy + y) * (1 + w * 3) + 1 + (ox + x) * 3; raw[o] = Math.round((v >> 11) * 255 / 31); raw[o + 1] = Math.round((v >> 5 & 63) * 255 / 63); raw[o + 2] = Math.round((v & 31) * 255 / 31); } });
  const i = Buffer.alloc(13); i.writeUInt32BE(w, 0); i.writeUInt32BE(h, 4); i[8] = 8; i[9] = 2;
  fs.writeFileSync(file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk("IHDR", i), chunk("IDAT", zlib.deflateSync(raw)), chunk("IEND", Buffer.alloc(0))]));
}
// N 0.12: the start is VAR, its keyboard rows and cells. The keys, and memory 1 as it was up to 0.11 (kept: one value of X-Y's RANGE,
// which is off, is not the factory's), for the tests of what plays
const ROW = { PTRN: 1, DENS: 3, ORDER: 5, TRANS: 8, TUPL: 10 }, CELL = [7, 9, 11, 12, 14, 16], MUTE = [0, 2, 4, 6], SNAP = [18, 19, 21, 23, 24, 26], K = { ON: 13, PAUSE: 15, LOT: 17, TAP: 20, TOP: 22, UNDO: 25 };
// (N 0.14 has new memories 1..8: 2..8 of that store, too, are marked as changed by RANGE X, so that they stay)
const old1 = () => { const s = new Uint8Array(fs.readFileSync(__dirname + "/fixtures/n-0.11-m1.store")); for (let m = 1; m < 8; m++) s[12040 + 2 * m] = 33; return s; };
// N 1.0: VAR's screen without what its cells had before: ORDER's pictures, the place in the route (to compare it with an older N's)
const varPlain = (f) => { const wipe = (x, y, w, h) => { for (let j = y; j < y + h; j++) f.fill(0, j * W + x, j * W + x + w); }; for (let c = 0; c < 6; c++) { const x = 51 + c * 23; for (let r = 0; r < 5; r++) wipe(x + 16, 25 + r * 35, 6, 9); wipe(x + 1, 95, 15, 28); wipe(x + 1, 95, 21, 14); } return f; };
const isVar = (z) => { const l = z.px(191, 23, 47, 1); return l.every((v) => v && v === l[0]); }, isMain = isVar;
// a panel at CH, the page that was HOME: HOME there as it was up to N 0.15 (once: CH, again: VAR; from VAR MOVES: VAR), SELECT and ALGORITHM on it the sound
function bootCH(file, saved) {
  const z = boot(file, saved || old1()), tap = z.tap, turn = z.turn, title = () => z.px(90, 2, 86, 18).join();
  z.isVar = () => isVar(z);
  z.rawtap = tap; tap(B.HOME); z.mv = title(); tap(B.HOME); const CH = title(); z.isCH = () => title() === CH;
  z.tap = (b) => { if (b !== B.HOME) return tap(b); if (title() === z.mv) return z.sbtn(b); const ch = z.isCH(); if (!z.isVar()) tap(b); if (!ch) { tap(b); tap(b); } };
  z.turn = (e, n) => { if (e > 1 || !z.isCH()) return turn(e, n); tap(B.EDIT); turn(e, n); for (let i = 0; i < 3; i++) tap(B.HOME); };
  return z;
}
// the eight of N 0.12 and 0.13, marked the same way
const old13 = () => { const s = new Uint8Array(fs.readFileSync(__dirname + "/fixtures/n-0.13.store")); for (let m = 0; m < 8; m++) s[12040 + 2 * m] ^= 1; return s; };
// that memory 1 and the factory's others, with pattern group a alone in every memory (N 0.9's come with six)
const oneGroup = () => { const s = old1(); for (let m = 0; m < 8; m++) { s.fill(0, 11584 + m * 24 + 4, 11584 + m * 24 + 24); const at = 11584 + 192 + m * 33 + 2; s[at] = (s[at] & 3) | 4; } return s; };
// N 0.13: TEMPO as the store has it (0..127, and from 128 the BPM those leave out), in BPM
const V127 = Array.from({ length: 128 }, (_, v) => 40 + Math.floor(v * 200 / 127)), GAPS = Array.from({ length: 201 }, (_, i) => 40 + i).filter((b) => !V127.includes(b)), CLK = 6088;
const bpmOf = (v) => (v < 128 ? V127[v] : GAPS[v - 128]);
module.exports = { varPlain, PAGES, bpmOf, CLK, boot, bootCH, old1, old13, isMain, ROW, CELL, MUTE, SNAP, K, ons, sheet, oneGroup, B, E };
