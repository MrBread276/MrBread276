#include <iostream>
#include <string>

struct Node {
  int val[3 * 3];
  Node* child[2 * 5] = {};
  int keys = 0;
  int total = 0;
  bool leaf = true;

  void CountTotal();
  void SplitChild(int pos);
  void InsertFree(int num);
  bool Exists(int num);
  int Next(int num, int min_num);
  int Prev(int num, int max_num);
  int Kth(int k);
  void Merge(int pos);
  int Fill(int pos);
  void Erase(int num);
};

Node* tree = new Node;

void Node::CountTotal() {
  total = keys;
  if (!leaf) {
    for (int i = 0; i <= keys; ++i) {
      total += child[i]->total;
    }
  }
}

bool Node::Exists(int num) {
  Node* cur = this;
  while (true) {
    int pos = 0;
    while (pos < cur->keys && cur->val[pos] < num) {
      ++pos;
    }
    if (pos < cur->keys && cur->val[pos] == num) {
      return true;
    }
    if (cur->leaf) {
      return false;
    }
    cur = cur->child[pos];
  }
}

void Node::SplitChild(int pos) {
  Node* left = child[pos];
  Node* right = new Node;
  right->leaf = left->leaf;
  right->keys = 4;
  for (int i = 0; i < 4; ++i) {
    right->val[i] = left->val[5 + i];
  }
  if (!left->leaf) {
    for (int i = 0; i < 5; ++i) {
      right->child[i] = left->child[5 + i];
    }
  }
  int middle = left->val[4];
  left->keys = 4;
  for (int i = keys; i > pos; --i) {
    child[i + 1] = child[i];
  }
  child[pos + 1] = right;
  for (int i = keys - 1; i >= pos; --i) {
    val[i + 1] = val[i];
  }
  val[pos] = middle;
  ++keys;
  left->CountTotal();
  right->CountTotal();
}

void Node::InsertFree(int num) {
  ++total;
  if (leaf) {
    int pos = keys;
    while (pos > 0 && val[pos - 1] > num) {
      val[pos] = val[pos - 1];
      --pos;
    }
    val[pos] = num;
    ++keys;
    return;
  }
  int pos = 0;
  while (pos < keys && val[pos] < num) {
    ++pos;
  }
  if (child[pos]->keys == 3 * 3) {
    SplitChild(pos);
    if (num > val[pos]) {
      ++pos;
    }
  }
  child[pos]->InsertFree(num);
}

void Insert(int num) {
  if (tree->Exists(num)) {
    return;
  }
  if (tree->keys == 3 * 3) {
    Node* new_root = new Node;
    new_root->leaf = false;
    new_root->child[0] = tree;
    new_root->total = tree->total;
    tree = new_root;
    tree->SplitChild(0);
  }
  tree->InsertFree(num);
}

int Node::Next(int num, int min_num) {
  if (leaf) {
    int i = 0;
    while (i < keys && val[i] <= num) {
      i++;
    }
    return (i == keys) ? min_num : std::min(min_num, val[i]);
  }
  int i = 0;
  while (i < keys && val[i] <= num) {
    i++;
  }
  return this->child[i]->Next(
      num, ((i == keys) ? min_num : std::min(min_num, val[i])));
}

int Node::Prev(int num, int max_num) {
  if (leaf) {
    int i = 0;
    while (i < keys && val[i] < num) {
      i++;
    }
    return (i == 0) ? max_num : std::max(max_num, val[i - 1]);
  }
  int i = 0;
  while (i < keys && val[i] < num) {
    i++;
  }
  return this->child[i]->Prev(
      num, ((i == 0) ? max_num : std::max(max_num, val[i - 1])));
}

int Node::Kth(int k) {
  for (int i = 0; i < keys; ++i) {
    if (!leaf) {
      if (k < child[i]->total) {
        return child[i]->Kth(k);
      }
      k -= child[i]->total;
    }
    if (k == 0) {
      return val[i];
    }
    --k;
  }
  return child[keys]->Kth(k);
}

void Node::Merge(int pos) {
  Node* left = child[pos];
  Node* right = child[pos + 1];
  left->val[left->keys] = val[pos];
  for (int i = 0; i < right->keys; ++i) {
    left->val[left->keys + 1 + i] = right->val[i];
  }
  for (int i = 0; i <= right->keys; ++i) {
    left->child[left->keys + 1 + i] = right->child[i];
  }
  left->keys += right->keys + 1;
  for (int i = pos; i + 1 < keys; ++i) {
    val[i] = val[i + 1];
    child[i + 1] = child[i + 2];
  }
  --keys;
  delete right;
  left->CountTotal();
}

int Node::Fill(int pos) {
  Node* cur = child[pos];
  if (pos > 0 && child[pos - 1]->keys >= 5) {
    Node* left = child[pos - 1];
    for (int i = cur->keys; i > 0; --i) {
      cur->val[i] = cur->val[i - 1];
    }
    for (int i = cur->keys + 1; i > 0; --i) {
      cur->child[i] = cur->child[i - 1];
    }
    cur->val[0] = val[pos - 1];
    cur->child[0] = left->child[left->keys];
    val[pos - 1] = left->val[left->keys - 1];
    --left->keys;
    ++cur->keys;
    left->CountTotal();
    cur->CountTotal();
    return pos;
  }
  if (pos < keys && child[pos + 1]->keys >= 5) {
    Node* right = child[pos + 1];
    cur->val[cur->keys] = val[pos];
    cur->child[cur->keys + 1] = right->child[0];
    val[pos] = right->val[0];
    for (int i = 0; i + 1 < right->keys; ++i) {
      right->val[i] = right->val[i + 1];
    }
    for (int i = 0; i < right->keys; ++i) {
      right->child[i] = right->child[i + 1];
    }
    --right->keys;
    ++cur->keys;
    right->CountTotal();
    cur->CountTotal();
    return pos;
  }
  if (pos == keys) {
    --pos;
  }
  Merge(pos);
  return pos;
}

void Node::Erase(int num) {
  --total;
  int pos = 0;
  while (pos < keys && val[pos] < num) {
    ++pos;
  }
  bool found = (pos < keys && val[pos] == num);
  if (leaf) {
    for (int i = pos; i + 1 < keys; ++i) {
      val[i] = val[i + 1];
    }
    --keys;
    return;
  }
  if (found) {
    if (child[pos]->keys >= 5) {
      num = val[pos] = child[pos]->Kth(child[pos]->total - 1);
    } else if (child[pos + 1]->keys >= 5) {
      num = val[pos] = child[pos + 1]->Kth(0);
      ++pos;
    } else {
      Merge(pos);
    }
  } else if (child[pos]->keys < 5) {
    pos = Fill(pos);
  }
  child[pos]->Erase(num);
  if (this == tree && keys == 0) {
    tree = child[0];
    delete this;
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  const int c_bch = 1000000001;
  std::string str;
  while (std::cin >> str) {
    int num;
    std::cin >> num;
    if (str == "insert") {
      Insert(num);
    } else if (str == "exists") {
      std::cout << ((tree->Exists(num)) ? "true" : "false") << '\n';
    } else if (str == "next") {
      int ans = tree->Next(num, c_bch);
      if (ans == c_bch) {
        std::cout << "none" << '\n';
      } else {
        std::cout << ans << '\n';
      }
    } else if (str == "prev") {
      int ans = tree->Prev(num, -c_bch);
      if (ans == -c_bch) {
        std::cout << "none" << '\n';
      } else {
        std::cout << ans << '\n';
      }
    } else if (str == "kth") {
      if (num < 0 || num >= tree->total) {
        std::cout << "none" << '\n';
      } else {
        std::cout << tree->Kth(num) << '\n';
      }
    } else if (str == "delete") {
      if (!tree->Exists(num)) {
        continue;
      }
      tree->Erase(num);
    }
  }
  return 0;
}
