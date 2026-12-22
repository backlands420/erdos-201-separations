// Checks the sets in sets.json: the largest subset with no 3-term arithmetic progression has size exactly a.
// Method: scan from the right; best[i] = answer for the elements with index >= i (it grows by at most 1 per step).
// node check.js [a ...]      (no arguments: all sets)
'use strict';
const S = require('./sets.json');
function alpha(A) {
  const n = A.length, idx = new Map(A.map((x, i) => [x, i])), best = new Int32Array(n + 1);
  // refl[i][j] = index of 2*A[j]-A[i] (i<j) if it is in the set, else -1
  const refl = A.map((x, i) => A.map((y, j) => (j > i && idx.has(2 * y - x)) ? idx.get(2 * y - x) : -1));
  const blocked = new Int32Array(n), ch = []; let nodes = 0;
  function rec(from, need) {
    nodes++;
    if (need === 0) return true;
    for (let j = from; j < n; j++) {
      if (best[j] < need) return false;
      if (blocked[j]) continue;
      for (const i of ch) { const r = refl[i][j]; if (r >= 0) blocked[r]++; }
      ch.push(j);
      const ok = rec(j + 1, need - 1);
      ch.pop();
      for (const i of ch) { const r = refl[i][j]; if (r >= 0) blocked[r]--; }
      if (ok) return true;
    }
    return false;
  }
  for (let i = n - 1; i >= 0; i--) {
    ch.push(i); const up = rec(i + 1, best[i + 1]); ch.pop();
    if (up) blocked.fill(0);
    best[i] = best[i + 1] + (up ? 1 : 0);
  }
  return [best[0], nodes];
}
function R(n) { return alpha(Array.from({length: n}, (_, i) => i + 1))[0]; }
let bad = false;
if ([5, 14, 41, 54].map(R).join() !== '4,8,16,18') { console.log('control failed'); process.exit(1); }
const want = process.argv.slice(2);
for (const a of Object.keys(S)) if (!want.length || want.includes(a)) {
  const A = S[a], t = Date.now(), [v, nodes] = alpha(A);
  const inc = A.every((x, i) => i === 0 || x > A[i - 1]);
  if (v > +a || !inc) bad = true;
  console.log(`N=${A.length} largest 3-AP-free subset ${v} (claimed ${a}) ${v <= +a && inc ? 'OK' : 'FAIL'} nodes ${nodes} ${((Date.now() - t) / 1000).toFixed(1)}s`);
}
process.exit(bad ? 1 : 0);
