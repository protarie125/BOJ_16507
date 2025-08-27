#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

using ll = int64_t;
using vl = vector<ll>;
using vvl = vector<vl>;

ll R, C, Q;
vvl K;
ll r1, c1, r2, c2;

vvl psums;

int main() {
  ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  cin >> R >> C >> Q;

  K = vvl(R, vl(C));
  for (auto&& row : K) {
    for (auto&& k : row) cin >> k;
  }

  psums = vvl(R + 1, vl(C + 1, 0));
  for (auto r = 0; r < R; ++r) {
    for (auto c = 0; c < C; ++c) {
      psums[r + 1][c + 1] = psums[r + 1][c] + K[r][c];
    }
  }
  for (auto c = 0; c < C; ++c) {
    for (auto r = 0; r < R; ++r) {
      psums[r + 1][c + 1] += psums[r][c + 1];
    }
  }

  while (0 < (Q--)) {
    cin >> r1 >> c1 >> r2 >> c2;
    ll ct = (r2 - r1 + 1) * (c2 - c1 + 1);

    ll ans = psums[r2][c2];
    ans -= psums[r1 - 1][c2];
    ans -= psums[r2][c1 - 1];
    ans += psums[r1 - 1][c1 - 1];

    ans /= ct;
    cout << ans << '\n';
  }

  return 0;
}
