// N, stage 2: COND (X-Y conducting) and SNAP (snapshots on the white keys), through the panel and MIDI.
//   node cond_test.js firmware.wasm
const { bootCH } = require("./panel.js");
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const STEP = 11025, BAR = STEP * 8; // 1/8 and 4/4 at 120 BPM
const B = { SEL: 3, GLO: 7, HOME: 8, SAVE: 9, ARP: 10, PLAY: 12, OCTUP: 1 };
const E = { K1: 2, K2: 3, K3: 4, K4: 5, PRESETS: 6 };
const WHITE = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26];
function boot(saved) {
  const z = bootCH(process.argv[2], saved);
  z.white = (i) => { z.X.web_keys(1 << WHITE[i - 1]); z.render(1323); z.X.web_keys(0); z.render(441); };
  z.store = (i) => z.shift(() => z.white(i));
  return z;
}
const ons = (out, ch, from = 0, to = 1e12) => out.filter((m) => m[1] === (0x90 | ch) && m[3] > 0 && m[0] >= from && m[0] < to);
const offs = (out, ch, from = 0) => out.filter((m) => m[1] === (0x80 | ch) && m[0] >= from);
const avg = (a) => a.reduce((x, y) => x + y, 0) / a.length;
const X_CC = (z, v) => z.X.web_midi_in(0xb0, 16, v), Y_CC = (z, v) => z.X.web_midi_in(0xb0, 17, v);

{ // the factory's conducting: X the drums' density, Y the bass's velocity gate, by CC 16 / 17 and by the knobs
  const count = (f) => { const z = boot(); f(z); z.tap(B.PLAY); const t0 = z.now(); z.render(STEP * 64); return { z, t0, n: [0, 1, 2, 3].map((c) => ons(z.out, c, t0).length) }; };
  const mid = count(() => {}), left = count((z) => X_CC(z, 0)), right = count((z) => X_CC(z, 127));
  check(left.n[3] === 0 && right.n[3] === mid.n[3] && mid.n[3] > 50, `X: part 4's DENSITY from none to every step (${left.n[3]} / ${mid.n[3]} / ${right.n[3]} notes)`);
  check(left.n[0] === 0 && right.n[0] >= mid.n[0], `X: part 1's too (${left.n[0]} / ${mid.n[0]} / ${right.n[0]})`);
  check(left.n[1] === mid.n[1] && mid.n[1] === right.n[1], `X: part 2, its amounts 0, as it was (${left.n[1]} / ${mid.n[1]} / ${right.n[1]})`);
  const knob = count((z) => { z.tap(B.ARP); z.turn(0, 127); });
  check(knob.n.join() === right.n.join(), `SELECT on COND is X: the same as CC 16 (${knob.n.join(" ")})`);
  const up = count((z) => Y_CC(z, 127)), v0 = avg(ons(mid.z.out, 0).map((m) => m[3])), v1 = avg(ons(up.z.out, 0).map((m) => m[3]));
  check(v1 > v0 + 15, `Y up: part 1 louder (velocity ${v0.toFixed(0)} -> ${v1.toFixed(0)})`);
  const gate = (r) => { const a = ons(r.z.out, 1)[0], f = offs(r.z.out, 1).find((m) => m[0] > a[0]); return f[0] - a[0]; };
  check(gate(up) > gate(mid) * 1.5, `Y up: part 2's gate longer (${gate(mid)} -> ${gate(up)} frames)`);
}
{ // amounts from the panel: part 2, TRANS by X at +63: an octave twice up at X's end, as far down at the other
  const z = boot();
  z.part(); z.go("MAP"); z.turn(E.K2, 1); z.turn(E.K3, 63); // MAP: PARAM TRANS, X AMT
  const lowest = () => { z.out.length = 0; z.tap(B.PLAY); z.render(STEP * 16); z.tap(B.PLAY); z.render(4410); return Math.min(...ons(z.out, 1).map((m) => m[2])); };
  const a = lowest(); X_CC(z, 127); const b = lowest(); X_CC(z, 0); const c = lowest(); X_CC(z, 64); const d = lowest();
  check(a === 36 && b === 60 && c === 12 && d === 36, `TRANS by X, +63, set on the page: ${c} / ${a} / ${b}, and ${d} in the middle again`);
}
{ // TIME by Y: while playing, part 4 goes to 1/32 and back, and is on the 1/16 grid again
  const z = boot();
  z.part(); z.part(); z.part(); z.go("MAP"); z.turn(E.K2, 4); z.turn(E.K4, 26); // part 4: TIME by Y, +26
  z.tap(B.PLAY); z.render(BAR);
  const t0 = [...new Set(ons(z.out, 3).map((m) => m[0]))][3]; // (the very first step comes a little late, with the clock's first tick)
  Y_CC(z, 127); z.render(BAR); const at = (n) => [...new Set(ons(z.out, 3).map((m) => m[0]))].slice(-n), fast = at(12); // (its beat has rests)
  const grid = (a, g) => a.slice(1).every((x, i) => { const r = (x - a[i]) / g; return Math.abs(r - Math.round(r)) * g < 300; }) && a.slice(1).some((x, i) => Math.abs(x - a[i] - g) < 300);
  check(grid(fast, STEP / 4), "Y up: part 4 at 1/32");
  Y_CC(z, 64); z.render(BAR); const slow = at(8);
  check(slow.every((x) => { const r = ((x - t0) % (STEP / 2) + STEP / 2) % (STEP / 2); return r < 300 || r > STEP / 2 - 300; }) && grid(slow, STEP / 2), "Y back: 1/16, on its grid");
}
{ // SNAP: store, change, recall (stopped: at once); a black key and an empty one do nothing
  const z = boot(), play = () => { z.out.length = 0; z.tap(B.PLAY); z.render(STEP * 32); z.tap(B.PLAY); z.render(8820); return [0, 1, 2, 3].map((c) => ons(z.out, c).map((m) => m[2]).sort().join(" ")).slice(1, 3).join("|"); };
  z.go("SNAP"); // SNAP
  const a = play();
  z.store(7);
  z.tap(B.HOME); z.part(); z.turn(E.K3, 5); // part 2 up 5
  const b = play();
  z.go("SNAP"); z.store(8);
  check(a !== b, "part 2 moved up 5: another phrase");
  z.white(7); check(play() === a, "snapshot 7: as it was stored");
  z.white(8); check(play() === b, "snapshot 8: the other");
  z.white(12); check(play() === b, "an empty one: nothing changes");
  z.X.web_keys(1 << 1); z.render(4410); z.X.web_keys(0); z.render(4410);
  z.out.length = 0; z.white(1); z.render(4410);
  check(z.out.length === 0, "on SNAP the keys play no notes");
  z.X.web_midi_in(0xc0, 16 + 7, 0); z.render(4410); check(play() === b, "program change 23: snapshot 8");
}
{ // BAR: a snapshot waits for the next bar, all of it from the bar's first step; NOW: at once
  const run = (now) => {
    const z = boot(); z.go("SNAP"); if (now) z.turn(E.K1, -1);
    z.X.web_midi_in(0xb0, 16, 0); z.render(441); z.store(5); // 5: X left: parts 1 and 4 silent
    z.X.web_midi_in(0xb0, 16, 64); z.render(441); z.store(6); // 6: the middle
    z.X.web_midi_in(0xb0, 16, 127); z.render(441);
    z.tap(B.PLAY); z.render(STEP * 3);
    const t0 = ons(z.out, 1)[0][0], at = z.now(); z.white(5); z.render(BAR * 2);
    return { last: Math.max(...ons(z.out, 3).map((m) => m[0])) - t0, at: at - t0, z, t0 };
  };
  const bar = run(false), now = run(true);
  check(bar.at < BAR / 2 && bar.last > BAR - STEP * 1.1 && bar.last < BAR - 100, `BAR: asked at ${(bar.at / STEP).toFixed(1)}/8, part 4 plays to the bar's end (last at ${(bar.last / STEP).toFixed(2)}/8) and not on the next`);
  check(now.last < now.at + STEP * 0.6, `NOW: it stops at once (asked ${(now.at / STEP).toFixed(1)}/8, last ${(now.last / STEP).toFixed(2)}/8)`);
  bar.z.white(6); bar.z.render(BAR * 2);
  const back = ons(bar.z.out, 3, bar.t0 + BAR * 1.5)[0];
  check(back && back[0] - bar.t0 >= BAR * 3 - 300, "another, later: from a bar on again");
}
{ // SAVE keeps conducting and snapshots with the memory, over a power-off; another memory has its own
  const z = boot();
  z.go("SNAP"); X_CC(z, 0); z.render(441); z.store(9); X_CC(z, 64); z.render(441);
  z.tap(B.SAVE); z.tap(B.SAVE); z.render(44100 * 3);
  const n = z.X.web_store_len(), saved = new Uint8Array(z.X.memory.buffer, z.X.web_store(), Math.max(n, 0)).slice();
  check(n > 0 && n <= 12276, `the store: ${n} of 12276 bytes`);
  const silent = (memory) => { const y = boot(saved); if (memory) y.turn(E.PRESETS, memory); y.go("SNAP"); y.white(9); y.render(4410); y.out.length = 0; y.tap(B.PLAY); y.render(STEP * 32); return ons(y.out, 3).length === 0; };
  check(silent(0), "after power-off: snapshot 9 is there, with its X");
  check(!silent(1), "memory 2: its own (9 empty)");
}
{ // the mod wheel is the matrix's alone (N 0.27)
  const n = () => { const z = boot(); z.go("SNAP"); z.turn(E.K2, 1); z.X.web_midi_in(0xb0, 1, 0); z.render(441); z.tap(B.PLAY); z.render(STEP * 32); return ons(z.out, 3).length; };
  check(n() > 0, "the mod wheel leaves X alone");
}
{ // a key held while the page changes to SNAP still ends its note
  const z = boot();
  z.X.web_keys(1 << 7); z.render(4410); z.go("SNAP"); z.X.web_keys(0); z.render(4410);
  check(ons(z.out, 0).length === 1 && offs(z.out, 0).length === 1, "a key let go on SNAP: its note ends");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
