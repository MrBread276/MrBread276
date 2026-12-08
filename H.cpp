#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <vector>

std::vector<std::pair<int, int>> tree;
std::vector<int> ys;

void Upd(int idx, int l, int r, int nl, int nr, int val) {
  if (nl > r || nr < l) {
    return;
  }
  if (nl <= l && nr >= r) {
    tree[idx].first += val;
  } else {
    Upd(idx * 2, l, (l + r) / 2, nl, std::min((l + r) / 2, nr), val);
    Upd(idx * 2 + 1, (l + r) / 2 + 1, r, std::max(nl, (l + r) / 2 + 1), nr,
        val);
  }
  if (tree[idx].first > 0) {
    tree[idx].second = ys[r + 1] - ys[l];
  } else if (l == r) {
    tree[idx].second = 0;
  } else {
    tree[idx].second = tree[idx * 2].second + tree[idx * 2 + 1].second;
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  int n;
  std::cin >> n;
  std::map<int, std::vector<int>> xx;
  std::map<int, int> id;
  for (int i = 0; i < n; i++) {
    int x1;
    int x2;
    int y1;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    id[y1] = 0;
    id[y2] = 0;
    xx[x1].push_back(y1);
    xx[x1].push_back(y2);
    xx[x1].push_back(1);
    xx[x2].push_back(y1);
    xx[x2].push_back(y2);
    xx[x2].push_back(-1);
  }
  for (auto& p : id) {
    p.second = ys.size();
    ys.push_back(p.first);
  }
  int m = (int)ys.size() - 1;
  if (m <= 0) {
    std::cout << 0;
    return 0;
  }
  tree.resize(4 * m);

  long long ans = 0;
  int prev = 0;
  bool first = true;
  for (auto& p : xx) {
    if (!first) {
      ans += (long long)tree[1].second * (p.first - prev);
    }
    first = false;
    prev = p.first;
    std::vector<int>& v = p.second;
    for (size_t j = 0; j < v.size(); j += 3) {
      Upd(1, 0, m - 1, id[v[j]], id[v[j + 1]] - 1, v[j + 2]);
    }
  }
  std::cout << ans;
  return 0;
}
