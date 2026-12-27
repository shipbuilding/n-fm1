// N's COND and SNAP pages as 240 x 240 PNGs: node cond_shot.js firmware.wasm outdir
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
const white = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26];
const key = (i) => { X.web_keys(1 << white[i - 1]); render(1323); X.web_keys(0); render(441); };
tap(10); render(4410); png("d0_cond.png");
X.web_encoder(2, 30); render(4410); X.web_encoder(3, -20); render(4410); X.web_encoder(4, 3); render(4410); X.web_encoder(5, -12); render(4410); png("d1_cond_xy.png");
tap(10); png("d2_clk.png"); tap(10); png("d3_mkv.png");
X.web_encoder(3, 31); render(2205); X.web_encoder(5, 2); render(2205); X.web_encoder(2, 5); render(2205); X.web_encoder(3, 31); render(2205); X.web_encoder(4, 20); render(2205); tap(12); render(88200 * 1.2); png("d3_mkv_play.png"); tap(8); render(8820); png("d9_home_fig.png"); tap(12); tap(10); X.web_encoder(4, 20); render(4410); png("d1_cond_mkv.png");
tap(7); png("d4_glo.png"); tap(7); png("d5_snap.png");
X.web_buttons(8); render(2205); key(16); X.web_buttons(0); render(4410); png("d6_snap_stored.png");
tap(12); render(22050); key(4); render(2205); png("d7_snap_wait_a.png"); render(6615); png("d7_snap_wait_b.png"); render(88200); png("d8_snap_in.png");
tap(8); render(4410); png("d9_home.png");
