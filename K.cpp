#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int n;
std::vector<std::vector<int>> a;
std::vector<std::vector<int>> ys;
std::vector<std::vector<long long>> fenvik;

void Update(int t, int y, long long pluss) {
  int m = ys[t].size();
  for (int i = std::lower_bound(ys[t].begin(), ys[t].end(), y) - ys[t].begin();
       i < m; i = i | (i + 1)) {
    fenvik[t][i] += pluss;
  }
}

long long Sum(int t, int b) {
  long long s = 0;
  for (int i =
           std::upper_bound(ys[t].begin(), ys[t].end(), b) - ys[t].begin() - 1;
       i >= 0; i = (i & (i + 1)) - 1) {
    s += fenvik[t][i];
  }
  return s;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);
  std::cin >> n;
  std::vector<int> xs;
  std::vector<int> group(n);
  std::vector<int> ycoord(n);
  std::vector<int> weight(n);
  for (int i = 0; i < n; i++) {
    int x;
    int y;
    int w;
    std::cin >> x >> y >> w;
    a.push_back({x, y, w, i});
  }
  sort(a.begin(), a.end());
  for (int i = 0; i < n; i++) {
    if (i == 0 || a[i][0] != a[i - 1][0]) {
      xs.push_back(a[i][0]);
    }
    group[a[i][3]] = xs.size() - 1;
    ycoord[a[i][3]] = a[i][1];
    weight[a[i][3]] = a[i][2];
  }
  int unic = xs.size();
  std::vector<std::vector<std::pair<int, int>>> lst(unic);
  for (int i = 0; i < n; i++) {
    for (int t = group[a[i][3]]; t < unic; t = t | (t + 1)) {
      lst[t].push_back({a[i][1], a[i][2]});
    }
  }
  ys.resize(unic);
  fenvik.resize(unic);
  for (int t = 0; t < unic; t++) {
    sort(lst[t].begin(), lst[t].end());
    for (size_t j = 0; j < lst[t].size(); j++) {
      ys[t].push_back(lst[t][j].first);
      fenvik[t].push_back(0);
    }
    for (size_t j = 0; j < lst[t].size(); j++) {
      Update(t, lst[t][j].first, lst[t][j].second);
    }
  }
  int q;
  std::cin >> q;
  for (int i = 0; i < q; i++) {
    std::string type;
    std::cin >> type;
    if (type == "get") {
      int xa;
      int yb;
      std::cin >> xa >> yb;
      int k = std::upper_bound(xs.begin(), xs.end(), xa) - xs.begin() - 1;
      long long ans = 0;
      for (int t = k; t >= 0; t = (t & (t + 1)) - 1) {
        ans += Sum(t, yb);
      }
      std::cout << ans << '\n';
    } else {
      int id;
      int w;
      std::cin >> id >> w;
      --id;
      long long d = w - weight[id];
      weight[id] = w;
      for (int t = group[id]; t < unic; t = t | (t + 1)) {
        Update(t, ycoord[id], d);
      }
    }
  }
  return 0;
}
