// N 0.23: VAR MOVES says every moving row's CHANCE; PAT: SEL + C D E F G A copies the part's pattern into group a..f; PAT and TOOLS stay on their group whatever plays
const fs = require("fs"), { boot, B, E, CELL, ROW } = require("./panel.js"), F = process.argv[2], O = __dirname + "/../build/old/n-0.22.wasm", BLACK = (a) => a.every((v) => !v);
let fails = 0; const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; }, mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
const pats = (s, m) => { const g = []; let at = 1960 + m * 516; for (let c = 0; c < 24; c++) { const p = []; for (let i = 0; i < s[11584 + m * 24 + c]; i++) { const n = []; do n.push(s[at] & 127); while (s[at++] > 127); p.push(n.join("+")); } g.push(p.join(" ")); } return g; }; // [group * 4 + part]
const P = (z, m, on) => { if (on) { z.tap(B.PLAY); z.render(88200); } const p = pats(z.save(), m); if (on) z.tap(B.PLAY); return p; }, diff = (a, b) => a.map((v, i) => (v !== b[i] ? "abcdef"[i >> 2] + (1 + i % 4) : 0)).filter(Boolean).join(" ");
const title = (z) => z.px(90, 2, 80, 17).join(), line = (z) => z.px(0, 19, 180, 16).join();
const to = (z, ...c) => z.shift((s) => { for (const i of c) { z.X.web_keys(1 << CELL[i]); z.render(1600); z.X.web_keys(0); z.render(1600); } });
const group = (z, c) => { z.go("VAR"); z.keys(ROW.PTRN); z.keys(CELL[c]); z.render(88200 * 2); }; // that group plays
if (fs.existsSync(O)) {
  const run = (f, m, s) => { const z = boot(f); mem(z, m); let h = 0; z.X.web_buttons(1 << B.PLAY); const L = z.X.web_out_l(), R = z.X.web_out_r(); for (let i = 0; i < s * 44100; i += 16) { if (i === 1600) z.X.web_buttons(0); z.X.web_render(16); const a = new Int32Array(z.X.memory.buffer, L, 16), b = new Int32Array(z.X.memory.buffer, R, 16); for (let j = 0; j < 16; j++) h = Math.imul(h ^ a[j], 16777619) ^ b[j]; } return h; };
  const d = []; for (let m = 0; m < 8; m++) if (run(F, m, m ? 12 : 40) !== run(O, m, m ? 12 : 40)) d.push(m + 1); check(!d.length, "the eight songs sound as in 0.22 " + d);
  const st = (f) => { const z = boot(f); mem(z, 1); for (const p of ["VAR", "COND", "MAP", "TOOLS", "PAT"]) { z.go(p); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 3 - k); z.keys(3); z.keys(9); } return z.save().join(); }; check(st(F) === st(O), "the same turns and keys, stopped: the same store");
}
{ // CHANCE
  const z = boot(F); z.go("MOVE"); const at = (i) => z.px(204, 44 + i * 29, 34, 18), bg = (a) => a.every((v) => v === a[0]);
  const s = [0, 1, 2, 3, 4].map((i) => (bg(at(i)) ? 0 : 1)).join(""); check(s === "10011", "memory 1: a number in the rows that go, none in the others: " + s);
  const a = at(0); z.turn(E.K4, -3); const b = at(0); z.turn(E.K4, 3); check(a.join() !== b.join() && at(0).join() === a.join(), "less than 100 %: another number; 100 again");
  const col = (p) => new Set(p).size; z.turn(E.K4, -3); check(b.includes(0xffff) && !a.includes(0xffff), "100 % grey, less white"); }
{ // copies
  const M = 1, z = boot(F); mem(z, M); const p0 = P(z, M); z.go("PAT"); const t = title(z), l = line(z);
  z.X.web_buttons(1 << B.SEL); z.render(1600); check(line(z) !== l, "SEL held: where to is on show"); z.X.web_buttons(0); z.render(1600);
  z.tap(B.SEL); const p1 = P(z, M); check(diff(p0, p1) === "a1", "SEL alone: a rest, as ever: " + diff(p0, p1));
  mem(z, M); z.go("PAT"); const q0 = P(z, M); to(z, 1); const q1 = P(z, M); check(q1[4] === q0[0] && diff(q0, q1).split(" ").every((v) => v === "b1"), "SEL + D: a1 into b1 alone: " + diff(q0, q1)); check(title(z) === t, "still on group a");
  to(z, 2, 4); const q2 = P(z, M); check(q2[8] === q0[0] && q2[16] === q0[0] && q2[0] === q0[0], "SEL + E, G: into c1 and e1");
  to(z, 0); z.shift(() => { for (const k of [0, 1, 6, 8, 18, 26]) z.keys(k); }); check(!diff(q2, P(z, M)), "its own key and the others with SEL: nothing, no rest either");
  z.part(2); to(z, 5); const q3 = P(z, M); check(q3[22] === q3[2], "CH3's too");
  z.shift(() => z.turn(E.SELECT, 1)); const t1 = title(z); check(t1 !== t, "SEL + SELECT: group b"); z.keys(9); const q5 = P(z, M); to(z, 0); const q4 = P(z, M); check(q4[2] === q5[6] && q4[2] !== q3[2] && diff(q5, q4) === "a3", "from the group on show, not the one that plays: " + diff(q5, q4)); check(title(z) === t1, "still on b"); }
{ // full: memory 1 has 516 of 516
  const z = boot(F); const p0 = P(z, 0); z.go("PAT"); const n = p0.map((v) => v.split(" ").length); z.part(2); to(z, 1); z.render(88200); const d = diff(p0, P(z, 0)); check(n[2] > n[6] ? !d : !d || d === "b3", `memory 1, CH3 (${n[2]} steps into ${n[6]}): ` + (d || "nothing"));
  let tried = 0, wrong = []; const y = boot(F); const size = (v) => v.split(/[ +]/).length; y.go("PAT"); let p = P(y, 0); for (let ch = 0; ch < 4; ch++) { for (let c = 1; c < 6; c++) { const fits = p.reduce((a, v) => a + (v ? size(v) : 0), 0) - size(p[c * 4 + ch]) + size(p[ch]) <= 516; to(y, c); y.render(88200); const r = P(y, 0); const ok = fits ? r[c * 4 + ch] === p[ch] : !diff(p, r); if (!ok) wrong.push("abcdef"[c] + (ch + 1)); tried += !fits; p = r; } y.part(); }
  check(!wrong.length && tried > 0, `memory 1, all copies: in where there is room, else nothing (${tried} did not fit) ${wrong}`); }
{ // into a group that is not there: all four
  const z = boot(F); mem(z, 1); const s = z.save(), M = 1; // group f out of the store: no notes, and not there
  const at = 11584 + 192 + M * 33 , W = 1960 + M * 516; const g = pats(s, M), keep = g.slice(0, 20).join(" ").split(" ").length;
  let o = W; for (let c = 0; c < 20; c++) for (let i = 0; i < s[11584 + M * 24 + c]; i++) while (s[o++] > 127); s.fill(0, o, W + 516); s.fill(0, 11584 + M * 24 + 20, 11584 + M * 24 + 24);
  let bit = -1; // (which bit says that f is there: found by trying)
  for (let i = 0; i < 32; i++) { const t = s.slice(); t[at + (i >> 3)] ^= 1 << (i & 7); const y = boot(F, t); mem(y, M); y.go("PAT"); to(y, 5); const r = P(y, M); if (r.slice(20).join() === r.slice(0, 4).join() && r[21]) { bit = i; check(true, "a group that is not there: all four parts' (bit " + i + ")"); check(r.slice(0, 20).join() === g.slice(0, 20).join(), "the other groups as they were"); break; } bit = -1; }
  check(bit >= 0, "one that is not there was found"); }
{ // the group stays
  const M = 1, z = boot(F); mem(z, M); z.go("PAT"); const t = title(z), idle = line(z); z.go("VAR"); z.keys(ROW.PTRN); z.tap(B.PLAY); z.go("PAT"); check(title(z) === t, "PAT opened while a plays: a");
  z.shift(() => z.turn(E.SELECT, 1)); z.shift(() => z.turn(E.SELECT, -1)); // to b and back to the one that plays
  const fx = (c) => { z.X.web_buttons(1 << B.FX); z.render(1600); z.X.web_keys(1 << CELL[c]); z.render(1600); z.X.web_keys(0); z.render(1600); z.X.web_buttons(0); z.render(44100 * 6); };
  fx(1); check(title(z) === t && line(z) !== idle, "b plays: PAT is still a's, and says so");
  const p0 = P(z, M, 1); z.keys(5); z.keys(8); const p1 = P(z, M, 1); check(/^a1$/.test(diff(p0, p1)), "keys go into a: " + diff(p0, p1));
  z.tap(B.SEQ); const tt = title(z); fx(2); check(title(z) === tt, "TOOLS: a's too, with c on"); z.turn(E.K1, 1); const p2 = P(z, M, 1); check(/^a1$/.test(diff(p1, p2)), "ROTATE turns a: " + diff(p1, p2));
  z.sbtn(B.SEQ); check(title(z) === t, "back on PAT: a"); z.go("CYC"); z.go("PAT"); const tc = title(z); check(tc !== t, "left and opened again: the one that plays, c"); z.shift(() => z.turn(E.SELECT, -2)); check(title(z) === t, "SEL + SELECT: a again"); }
{ // REC, and after it
  const M = 1, z = boot(F); mem(z, M); z.go("PAT"); const t = title(z), p0 = P(z, M); z.tap(B.PLAY); z.tap(B.REC); z.keys(0);
  to(z, 3); const mid = title(z); check(mid === t, "REC: SEL + a key copies nothing"); z.X.web_buttons(1 << B.FX); z.render(1600); z.X.web_buttons(0); z.render(1600); z.tap(B.FX); z.render(1600);
  z.tap(B.REC); const p1 = P(z, M, 1); check(!/[b-f]/.test(diff(p0, p1)), "only a is another: " + diff(p0, p1)); }
{ // REC from PAT, the group moves meanwhile (by itself), and after it the keys still go into a
  const M = 1, z = boot(F); mem(z, M); z.go("MOVE"); z.keys(ROW.PTRN); z.turn(E.K3, -4); z.turn(E.K3, 1); z.go("PAT"); const t = title(z), p0 = P(z, M); z.tap(B.PLAY); z.tap(B.REC); z.keys(0); z.keys(2); z.render(44100 * 5); z.keys(4); z.tap(B.REC); check(title(z) === t, "REC over: a's still"); z.keys(5); z.render(44100 * 4); z.keys(7); const p1 = P(z, M, 1); check(/^a1$/.test(diff(p0, p1)), "every bar another group, all keys in a: " + diff(p0, p1) + " = " + p1[0]); }
{ // nothing of the yellow stays on the roll
  const z = boot(F); mem(z, 1); z.go("PAT"); const a = z.px(0, 34, 240, 206).join(); z.X.web_buttons(8); z.render(1600); for (const c of [1, 2, 3, 4, 5]) { z.X.web_keys(1 << CELL[c]); z.render(1600); z.X.web_keys(0); z.render(1600); } z.X.web_buttons(0); z.render(1600); check(z.px(0, 34, 240, 206).join() === a, "the roll as it was after the copies"); }
console.log(fails ? fails + " FAILED" : "ALL PASSED"); process.exit(fails ? 1 : 0);
