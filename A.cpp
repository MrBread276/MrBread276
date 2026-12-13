#include <iostream>

struct Node {
  int hight = 0;
  Node* left = nullptr;
  Node* right = nullptr;
  Node* parent = nullptr;
  int val = 0;
};

Node* tree = nullptr;

void GetHight(Node* cur) {
  int left_hight = (cur->left == nullptr) ? 0 : cur->left->hight;
  int right_hight = (cur->right == nullptr) ? 0 : cur->right->hight;
  cur->hight = std::max(left_hight, right_hight) + 1;
}

int Balance(Node* cur) {
  int left_hight = (cur->left == nullptr) ? 0 : cur->left->hight;
  int right_hight = (cur->right == nullptr) ? 0 : cur->right->hight;
  return right_hight - left_hight;
}

void RightRotate(Node* cur) {
  Node* new_root = cur->left;
  Node* subtree = new_root->right;
  Node* old_parent = cur->parent;
  new_root->right = cur;
  cur->parent = new_root;
  cur->left = subtree;
  if (subtree != nullptr) {
    subtree->parent = cur;
  }
  new_root->parent = old_parent;
  if (old_parent != nullptr) {
    if (old_parent->left == cur) {
      old_parent->left = new_root;
    } else {
      old_parent->right = new_root;
    }
  } else {
    tree = new_root;
  }
  GetHight(cur);
  GetHight(new_root);
}

void LeftRotate(Node* cur) {
  Node* new_root = cur->right;
  Node* subtree = new_root->left;
  Node* old_parent = cur->parent;
  new_root->left = cur;
  cur->parent = new_root;
  cur->right = subtree;
  if (subtree != nullptr) {
    subtree->parent = cur;
  }
  new_root->parent = old_parent;
  if (old_parent != nullptr) {
    if (old_parent->left == cur) {
      old_parent->left = new_root;
    } else {
      old_parent->right = new_root;
    }
  } else {
    tree = new_root;
  }

  GetHight(cur);
  GetHight(new_root);
}

void Insert(Node* cur, int x) {
  if (cur == nullptr) {
    cur = new Node;
    cur->val = x;
    cur->hight = 1;
    tree = cur;
    return;
  }
  if (cur->val > x) {
    if (cur->left == nullptr) {
      Node* new_node = new Node;
      new_node->val = x;
      new_node->hight = 1;
      new_node->parent = cur;
      cur->left = new_node;
    } else {
      Insert(cur->left, x);
    }
  } else if (cur->val < x) {
    if (cur->right == nullptr) {
      Node* new_node = new Node;
      new_node->val = x;
      new_node->hight = 1;
      new_node->parent = cur;
      cur->right = new_node;
    } else {
      Insert(cur->right, x);
    }
  } else {
    return;
  }

  GetHight(cur);
  int bal = Balance(cur);

  if (bal > 1 && x > cur->right->val) {
    LeftRotate(cur);
  } else if (bal < -1 && x < cur->left->val) {
    RightRotate(cur);
  } else if (bal > 1 && x < cur->right->val) {
    RightRotate(cur->right);
    LeftRotate(cur);
  } else if (bal < -1 && x > cur->left->val) {
    LeftRotate(cur->left);
    RightRotate(cur);
  }
}

int LowerBound(Node* cur, int x) {
  int ans = -1;
  while (cur != nullptr) {
    if (cur->val >= x) {
      ans = cur->val;
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  const int c_bch = 1000000000;
  int q;
  std::cin >> q;
  char pr_p = ' ';
  int pr_y = 0;
  for (int i = 0; i < q; ++i) {
    char p;
    std::cin >> p;
    int x;
    if (p == '+') {
      std::cin >> x;
      if (i == 0 || pr_p != '?') {
        if (tree == nullptr) {
          Insert(nullptr, x);
        } else {
          Insert(tree, x);
        }
      } else {
        int cur_val = (x + pr_y) % c_bch;
        if (tree == nullptr) {
          Insert(nullptr, cur_val);
        } else {
          Insert(tree, cur_val);
        }
      }
      pr_p = '+';
    } else {
      std::cin >> x;
      pr_y = LowerBound(tree, x);
      std::cout << pr_y << "\n";
      pr_p = '?';
    }
  }
  return 0;
}
