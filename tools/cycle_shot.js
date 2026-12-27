// CYCLE's screens as 240 x 240 PNGs: node pascal_shot.js firmware.wasm outdir
const fs = require("fs"), zlib = require("zlib");
const X = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(process.argv[2])), {}).exports;
const out = process.argv[3], W = 240;
const render = (n) => { for (let d = 0; d < n; d += 1024) X.web_render(Math.min(1024, n - d)); };
const T = []; for (let n = 0; n < 256; n++) { let c = n; for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1; T[n] = c >>> 0; }
const crc = (b) => { let c = ~0; for (const x of b) c = T[(c ^ x) & 255] ^ (c >>> 8); return ~c >>> 0; };
const ch = (t, d) => { const l = Buffer.alloc(4); l.writeUInt32BE(d.length); const td = Buffer.concat([Buffer.from(t), d]); const c = Buffer.alloc(4); c.writeUInt32BE(crc(td)); return Buffer.concat([l, td, c]); };
function png(name) {
  const f = new Uint16Array(X.memory.buffer, X.web_fb(), W * W), raw = Buffer.alloc(W * (1 + W * 3));
  for (let y = 0; y < W; y++) for (let x = 0; x < W; x++) {
    let v = f[y * W + x]; v = ((v >> 8) & 255) | ((v & 255) << 8);
    const o = y * (1 + W * 3) + 1 + x * 3;
    raw[o] = Math.round(((v >> 11) & 31) * 255 / 31); raw[o + 1] = Math.round(((v >> 5) & 63) * 255 / 63); raw[o + 2] = Math.round((v & 31) * 255 / 31);
  }
  const h = Buffer.alloc(13); h.writeUInt32BE(W, 0); h.writeUInt32BE(W, 4); h[8] = 8; h[9] = 2;
  fs.writeFileSync(out + "/" + name, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), ch("IHDR", h), ch("IDAT", zlib.deflateSync(raw)), ch("IEND", Buffer.alloc(0))]));
}
const tap = (b) => { X.web_buttons(1 << b); render(2205); X.web_buttons(0); render(2205); };
X.web_boot(); render(44100 * 2.7);
png("c0_home.png");
tap(12); render(44100 * 2.1); png("c1_home_play.png");
tap(11); render(44100 * 1.0); png("c2_cyc.png");
X.web_encoder(2, 1); render(4410); X.web_encoder(3, 2); render(44100 * 0.8); png("c3_cyc_art.png");
tap(8); tap(12); render(4410);
X.web_buttons(1 << 3); render(2205); X.web_buttons((1 << 3) | 2); render(2205); X.web_buttons(0); render(4410);
tap(13); X.web_keys(1 << 7); render(4410); X.web_keys(0); render(4410); X.web_keys(1 << 11); render(4410); X.web_keys(0); render(44100*0.3); png("c4_rec.png");
