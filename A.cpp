#include <algorithm>
#include <cmath>
#include <iostream>
#include <stack>
#include <vector>

std::vector<std::vector<std::pair<long long, int>>> table;
std::vector<int> a;

long long Posmin(int k, int l, int r) {
  if (table[k][l].first < table[k][r - std::pow(2, k) + 1].first) {
    return table[k][l].second;
  }
  return table[k][r - std::pow(2, k) + 1].second;
}

int Ans(int l, int r) {
  int idx = Posmin((int)(std::log(r - l + 1) / std::log(2)), l - 1, r - 1);
  if (idx != l - 1 && idx != r - 1) {
    return std::min(
        a[Posmin((int)(std::log(idx - l + 1) / std::log(2)), l - 1, idx - 1)],
        a[Posmin((int)(std::log(r - idx - 1) / std::log(2)), idx + 1, r - 1)]);
  }
  if (idx == l - 1) {
    return a[Posmin((int)(std::log(r - idx - 1) / std::log(2)), idx + 1,
                    r - 1)];
  }
  return a[Posmin((int)(std::log(idx - l + 1) / std::log(2)), l - 1, idx - 1)];
}

void BuildLevel(int i, int n) {
  std::stack<std::vector<int>> left;
  std::stack<std::vector<int>> right;
  for (int j = 0; j < n; j++) {
    if (left.size() + right.size() < pow(2, i)) {
      if (left.size() + right.size() == 0) {
        right.push({a[j], a[j], j, j});
      } else {
        if (right.top()[1] <= a[j]) {
          right.push({a[j], right.top()[1], j, right.top()[3]});
        } else {
          right.push({a[j], a[j], j, j});
        }
      }
      if (right.size() == pow(2, i)) {
        table[i].push_back({right.top()[1], right.top()[3]});
      }
    } else {
      if (left.empty()) {
        while (!right.empty()) {
          if (left.empty()) {
            left.push({right.top()[0], right.top()[0], right.top()[2],
                       right.top()[2]});
          } else {
            if (left.top()[1] < right.top()[0]) {
              left.push({right.top()[0], left.top()[1], right.top()[2],
                         left.top()[3]});
            } else {
              left.push({right.top()[0], right.top()[0], right.top()[2],
                         right.top()[2]});
            }
          }
          right.pop();
        }
        left.pop();
        right.push({a[j], a[j], j, j});
      } else {
        left.pop();
        if (right.top()[1] <= a[j]) {
          right.push({a[j], right.top()[1], j, right.top()[3]});
        } else {
          right.push({a[j], a[j], j, j});
        }
      }
      if (!left.empty() && left.top()[1] < right.top()[1]) {
        table[i].push_back({left.top()[1], left.top()[3]});
      } else {
        table[i].push_back({right.top()[1], right.top()[3]});
      }
    }
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);
  int n;
  int q;
  std::cin >> n >> q;
  table.resize((int)(std::log(n) / std::log(2)) + 1);
  for (int i = 0; i < n; i++) {
    int p;
    std::cin >> p;
    a.push_back(p);
    table[0].push_back({p, i});
  }
  for (size_t i = 1; i < table.size(); i++) {
    BuildLevel(i, n);
  }
  for (int i = 0; i < q; i++) {
    int l;
    int r;
    std::cin >> l >> r;
    std::cout << Ans(l, r) << '\n';
  }
  return 0;
}
