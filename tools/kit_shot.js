// N's DRUMS as 240 x 240 PNGs: node kit_shot.js firmware.wasm outdir
const fs = require("fs"), zlib = require("zlib");
const X = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(process.argv[2])), {}).exports;
const out = process.argv[3], W = 240;
const render = (n) => { for (let d = 0; d < n; d += 64) X.web_render(Math.min(64, n - d)); };
const T = []; for (let n = 0; n < 256; n++) { let c = n; for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1; T[n] = c >>> 0; }
const crc = (b) => { let c = ~0; for (const x of b) c = T[(c ^ x) & 255] ^ (c >>> 8); return ~c >>> 0; };
const ch = (t, d) => { const l = Buffer.alloc(4); l.writeUInt32BE(d.length); const td = Buffer.concat([Buffer.from(t), d]); const c = Buffer.alloc(4); c.writeUInt32BE(crc(td)); return Buffer.concat([l, td, c]); };
const shots = [];
function png(file, w, h, px) {
  const raw = Buffer.alloc(h * (1 + w * 3));
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const v = px(x, y), o = y * (1 + w * 3) + 1 + x * 3; raw[o] = Math.round(((v >> 11) & 31) * 255 / 31); raw[o + 1] = Math.round(((v >> 5) & 63) * 255 / 63); raw[o + 2] = Math.round((v & 31) * 255 / 31); }
  const h2 = Buffer.alloc(13); h2.writeUInt32BE(w, 0); h2.writeUInt32BE(h, 4); h2[8] = 8; h2[9] = 2;
  fs.writeFileSync(out + "/" + file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), ch("IHDR", h2), ch("IDAT", zlib.deflateSync(raw)), ch("IEND", Buffer.alloc(0))]));
}
const shot = () => shots.push(new Uint16Array(X.memory.buffer, X.web_fb(), W * W).slice());
const tap = (b) => { X.web_buttons(1 << b); render(2205); X.web_buttons(0); render(2205); };
X.web_boot(); render(44100 * 2.7);
tap(12); render(33000); shot(); tap(12); render(44100); // HOME, playing
X.web_buttons(8); render(2205); X.web_buttons(9); render(2205); X.web_buttons(0); render(4410); // SHIFT + OCT-: part 4
tap(6); render(4410); shot(); // SND: the kit
X.web_keys((1 << 7) | (1 << 9) | (1 << 13)); render(4410); shot(); X.web_keys(0); render(88200); // C D F#
X.web_encoder(2, 9); X.web_encoder(3, -12); render(8820); tap(12); render(30000); shot(); tap(12);
png("kit_sheet.png", W * 4 + 24, W, (x, y) => { const i = Math.floor(x / (W + 8)), u = x % (W + 8); if (u >= W || !shots[i]) return 0x7bef; const v = shots[i][y * W + u]; return ((v >> 8) & 255) | ((v & 255) << 8); });
