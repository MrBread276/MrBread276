#include <iostream>
#include <string>
#include <vector>

struct Heap {
  explicit Heap(int q);
  void Insert(long long x, int id);
  void DecreaseKey(int id, long long d);
  long long GetMin() const;
  void ExtractMin();

 private:
  void Swap(int a, int b);
  void SiftUp(int cur);
  void SiftDown(int cur);

  std::vector<std::pair<long long, long long>> arr_;
  std::vector<int> pos_;
};

Heap::Heap(int q) : arr_(1, {0, 0}), pos_(q, 0) {}

void Heap::Swap(int a, int b) {
  std::swap(pos_[arr_[a].second], pos_[arr_[b].second]);
  std::swap(arr_[a], arr_[b]);
}

void Heap::SiftUp(int cur) {
  while (cur > 1 && arr_[cur / 2].first > arr_[cur].first) {
    Swap(cur, cur / 2);
    cur /= 2;
  }
}

void Heap::SiftDown(int cur) {
  int size = arr_.size();
  while (true) {
    int smallest = cur;
    int left = cur * 2;
    int right = cur * 2 + 1;
    if (left < size && arr_[left].first < arr_[smallest].first) {
      smallest = left;
    }
    if (right < size && arr_[right].first < arr_[smallest].first) {
      smallest = right;
    }
    if (smallest == cur) {
      break;
    }
    Swap(cur, smallest);
    cur = smallest;
  }
}

void Heap::Insert(long long x, int id) {
  pos_[id] = arr_.size();
  arr_.push_back({x, id});
  SiftUp(arr_.size() - 1);
}

void Heap::DecreaseKey(int id, long long d) {
  arr_[pos_[id]].first -= d;
  SiftUp(pos_[id]);
}

long long Heap::GetMin() const { return arr_[1].first; }

void Heap::ExtractMin() {
  Swap(1, arr_.size() - 1);
  arr_.pop_back();
  SiftDown(1);
}

void ProcessQuery(Heap& heap, const std::string& k, int i) {
  if (k == "decreaseKey") {
    int z;
    int d;
    std::cin >> z >> d;
    heap.DecreaseKey(z - 1, d);
  } else if (k == "insert") {
    int x;
    std::cin >> x;
    heap.Insert(x, i);
  } else if (k == "getMin") {
    std::cout << heap.GetMin() << '\n';
  } else {
    heap.ExtractMin();
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int q;
  std::cin >> q;
  Heap heap(q);
  for (int i = 0; i < q; i++) {
    std::string k;
    std::cin >> k;
    ProcessQuery(heap, k, i);
  }
  return 0;
}
