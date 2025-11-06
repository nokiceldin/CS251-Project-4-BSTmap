#pragma once

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

using namespace std;

template <typename KeyT, typename ValT>
class BSTMap {
 private:
  struct BSTNode {
    const KeyT key;  // This member should never change after initialization!
    ValT value;
    BSTNode* parent;
    BSTNode* left;
    BSTNode* right;

    // This is fancy constructor syntax
    // Don't worry too much about it -- it's just necesssary for the const
    // member.
    BSTNode(KeyT key, ValT value, BSTNode* parent)
        : key(key),
          value(value),
          parent(parent),
          left(nullptr),
          right(nullptr) {
    }
  };

  BSTNode* root;
  size_t sz;

  // Utility pointer for begin and next.
  BSTNode* curr;

  // TODO_STUDENT: add private helper function definitions here
  void clearHelper(BSTNode* node) {
    if (node == nullptr) {
      return;
    }
    clearHelper(node->left);
    clearHelper(node->right);
    delete node;
  }

  void toStringHelper(BSTNode* node, ostringstream& oss) const {
    if (node == nullptr) {
      return;
    }
    toStringHelper(node->left, oss);
    oss << node->key << ": " << node->value << endl;
    toStringHelper(node->right, oss);
  }

  BSTNode* copyHelper(const BSTNode* otherNode, BSTNode* parentNode) {
    if (otherNode == nullptr) {
      return nullptr;
    }

    BSTNode* newNode =
        new BSTNode(otherNode->key, otherNode->value, parentNode);
    newNode->left = copyHelper(otherNode->left, newNode);
    newNode->right = copyHelper(otherNode->right, newNode);
    return newNode;
  }

  BSTNode* findMin(BSTNode* cuur) {
    while (curr && curr->left) {
      curr = curr->left;
      return curr;
    }
  }

  BSTNode* findNextNode(BSTNode* curr) {
    if (!curr) {
      return nullptr;
    }
    if (curr->right) {
      curr = curr->right;
      while (curr->left) {
        curr = curr->left;
        return curr;
      }
    }

    BSTNode* p = curr->parent;
    while (p && curr == p->right) {
      curr = p;
      p = p->parent;
    }
    return p;
  }

 public:
  /**
   * Creates an empty `BSTMap`. Runs in O(1).
   */
  BSTMap() {
    root = nullptr;
    sz = 0;
    curr = nullptr;
  }

  /**
   * Checks if the `BSTMap` is empty. Runs in O(1).
   */
  bool empty() const {
    return sz == 0;
  }

  /**
   * Returns the number of mappings in the `BSTMap`. Runs in O(1).
   */
  size_t size() const {
    return sz;
  }

  /**
   * Adds the mapping `{key -> value}` to the `BSTMap`. If the key already
   * exists, does not update the mapping (like the C++ STL map).
   *
   * Uses the key to determine the location in the underlying BST. Creates
   * exactly one new node.
   *
   * Runs in O(H), where H is the height of the tree.
   */
  void insert(KeyT key, ValT value) {
    if (root == nullptr) {
      root = new BSTNode(key, value, nullptr);
      sz = sz + 1;
      return;
    }

    BSTNode* curr = root;
    BSTNode* parent = nullptr;

    while (curr != nullptr) {
      parent = curr;
      if (key < curr->key) {
        curr = curr->left;
      } else if (key > curr->key) {
        curr = curr->right;
      } else {
        return;
      }
    }
    BSTNode* newNode = new BSTNode(key, value, parent);
    if (key < parent->key) {
      parent->left = newNode;
    } else {
      parent->right = newNode;
    }

    sz = sz + 1;
  }

  /**
   * Return a reference to the value stored for `key` in the map.
   *
   * If key is not present in the map, throw `out_of_range` exception.
   *
   * Runs in O(H), where H is the height of the tree.
   */
  ValT& at(const KeyT& key) const {
    BSTNode* curr = root;

    while (curr != nullptr) {
      if (key == curr->key) {
        return curr->value;
      } else if (key < curr->key) {
        curr = curr->left;
      } else {
        curr = curr->right;
      }
    }
    throw out_of_range("Key not found in the map.");
  }

  /**
   * Returns `true` if the key is present in the map, and false otherwise.
   *
   * Runs in O(H), where H is the height of the tree.
   */
  bool contains(const KeyT& key) const {
    BSTNode* curr = root;

    while (curr != nullptr) {
      if (key == curr->key) {
        return true;
      } else if (key < curr->key) {
        curr = curr->left;
      } else {
        curr = curr->right;
      }
    }
    return false;
  }

  /**
   * Empties the `BSTMap`, freeing all memory it controls.
   *
   * Runs in O(N), where N is the number of mappings.
   */
  void clear() {
    clearHelper(root);
    root = nullptr;
    sz = 0;
    curr = nullptr;
  }

  /**
   * Destructor, cleans up the `BSTMap`.
   *
   * Runs in O(N), where N is the number of mappings.
   */
  ~BSTMap() {
    clear();
  }

  /**
   * Converts the `BSTMap` to a string representation, with the values
   * in-order by key.
   *
   * Example:
   *
   * ```c++
   * BSTMap<string, int> names;
   * names.insert("Gwen", 10);
   * names.insert("Jen", 5);
   * names.insert("Ben", 10);
   * names.insert("Sven", 7);
   * ```
   *
   * Calling `names.to_string()` would return the following **multi-line**
   * string:
   *
   * ```text
   * Ben: 10
   * Gwen: 10
   * Jen: 5
   * Sven: 7
   * ```
   *
   * Runs in O(N), where N is the number of mappings.
   */
  string to_string() const {
    ostringstream oss;
    toStringHelper(root, oss);
    return oss.str();
  }

  /**
   * Copy constructor.
   *
   * Copies the mappings from the provided `BSTMap`.
   * The internal tree structure must be copied exactly.
   *
   * Runs in O(N), where N is the number of mappings in `other`.
   */
  BSTMap(const BSTMap& other) {
    root = nullptr;
    sz = 0;
    curr = nullptr;

    if (other.root != nullptr) {
      root = copyHelper(other.root, nullptr);
      sz = other.sz;
    }
  }

  /**
   * Assignment operator; `operator=`.
   *
   * Clears this tree, and copies the mappings from the provided `BSTMap`.
   * The internal tree structure must be copied exactly.
   *
   * Runs in O(N + O), where N is the number of mappings in `this`, and O is
   * the number of mappings in `other`.
   */
  BSTMap& operator=(const BSTMap& other) {
    if (this == &other) {
      return *this;
    }

    clear();

    if (other.root != nullptr) {
      root = copyHelper(other.root, nullptr);
      sz = other.sz;
    } else {
      root = nullptr;
      sz = 0;
    }

    curr = nullptr;

    return *this;
  }

  // =========================================================================

  /**
   * Locates the smallest key in the BSTMap, and removes and returns its
   * mapping. If the `BSTMap` is empty, throws a `runtime_error`.
   *
   * Creates no new nodes, and does not update the key or value of any
   * existing nodes.
   *
   * Runs in O(H), where H is the height of the tree.
   */
  pair<KeyT, ValT> remove_min() {
    // TODO_STUDENT

    if (root == nullptr) {
      throw runtime_error("Cant remove min on empty BSTMap.");
    }

    BSTNode* node = root;
    while (node->left != nullptr) {
      node = node->left;
    }

    KeyT smallestKey = node->key;
    ValT smallestVal = node->value;

    BSTNode* child = node->right;
    BSTNode* parent = node->parent;

    if (parent == nullptr) {
      root = child;
      if (child != nullptr) {
        child->parent = nullptr;
      }
    } else if (parent->left == node) {
      parent->left = child;
      if (child != nullptr) {
        child->parent = parent;
      }
    } else {
      parent->right = child;
      if (child != nullptr) {
        child->parent = parent;
      }
    }

    delete node;
    sz--;
    curr = nullptr;

    return {smallestKey, smallestVal};
  }

  /**
   * Checks if the contents of `this` and `other` are equivalent.
   *
   * Two `BSTMap` objects are equivalent if they contain the same
   * mappings from key to value. To be equivalent, the two `BSTMap`
   * objects need not have the same internal tree structure.
   *
   *
   * Two different approaches could be used here.
   *
   * Approach #1:
   * Runs in worst-case O(N) time, using worst-case O(N) heap space,
   * where N is the maximum number of nodes in either of the `BSTMap`
   * objects. Since you cannot include other C++ classes, the extra
   * space in this approach would have to be used with arrays or
   * with `string` objects.
   *
   * Approach #2:
   * Runs in worst-case O(N*H) time, using worst-case O(1) space on
   * the heap, where N is the maximum number of nodes in either of
   * the `BSTMap` objects and H is the largest height between the two
   * `BSTMap` objects.
   *
   */
  bool operator==(const BSTMap& other) const {
    // TODO_STUDENT
    if (this->sz != other.sz) {
      return false;
    }
    return this->to_string() == other.to_string();
  }

  /**
   * Resets internal state for an iterative inorder traversal.
   *
   * See `next` for usage details. Modifies nothing except for `curr`.
   *
   * O(H), where H is the maximum height of the tree.
   */
  void begin() {
    curr = root;
    while (curr != nullptr && curr->left != nullptr) {
      curr = curr->left;
    }
  }

  /**
   * Uses the internal state to return the next in-order key and value
   * by reference, and advances the internal state. Returns `true` if the
   * reference parameters were set, and `false` otherwise.
   *
   * Example usage:
   *
   * ```c++
   * BSTMap<string, int> bst;
   * bst.begin();
   * string key;
   * int value;
   * while (bst.next(key, val)) {
   *   cout << key << ": " << val << endl;
   * }
   * ```
   *
   * Modifies nothing except for `curr`.
   *
   * Runs in worst-case O(H) where H is the height of the tree.
   */
  bool next(KeyT& key, ValT& val) {
    // TODO_STUDENT
    if (curr == nullptr) {
      return false;
    }

    key = curr->key;
    val = curr->value;

    if (curr->right != nullptr) {
      BSTNode* node = curr->right;
      while (node->left != nullptr) {
        node = node->left;
      }
      curr = node;
    } else {
      BSTNode* node = curr;
      BSTNode* parent = node->parent;
      while (parent != nullptr && node == parent->right) {
        node = parent;
        parent = parent->parent;
      }
      curr = parent;
    }
    return true;
  }

  // =========================================================================

  /**
   * Removes the mapping for the given key from the `BSTMap`, and returns the
   * value.
   *
   * Throws `out_of_range` if the key is not present in the map. Creates no new
   * nodes, and does not update the key or value of any existing nodes.
   *
   * Runs in worst-case O(H) where H is the height of the tree.
   */
  ValT erase(const KeyT& key) {
    // TODO_STUDENT
    if (root == nullptr) {
      throw out_of_range("Key not found");
    }

    BSTNode* node = root;
    while (node != nullptr && (key != node->key)) {
      if (key < node->key) {
        node = node->left;
      } else {
        node = node->right;
      }
    }
    if (node == nullptr) {
      throw out_of_range("Key not found");
    }

    ValT result = node->value;
    BSTNode* parent = node->parent;

    // No left child, replace with right child
    if (node->left == nullptr) {
      BSTNode* child = node->right;

      if (parent == nullptr) {
        root = child;
      } else if (parent->left == node) {
        parent->left = child;
      } else {
        parent->right = child;
      }

      if (child != nullptr) {
        child->parent = parent;
      }

      delete node;
      sz--;
      curr = nullptr;
      return result;
    }

    // No right child, replace with left
    if (node->right == nullptr) {
      BSTNode* child = node->left;

      if (parent == nullptr) {
        root = child;
      } else if (parent->left == node) {
        parent->left = child;
      } else {
        parent->right = child;
      }

      if (child != nullptr) {
        child->parent = parent;
      }

      delete node;
      sz--;
      curr = nullptr;
      return result;
    }

    // Two children
    BSTNode* nextNode = node->right;
    while (nextNode->left != nullptr) {
      nextNode = nextNode->left;
    }

    if (nextNode->parent != node) {
      BSTNode* nnParent = nextNode->parent;
      BSTNode* nnRchild = nextNode->right;

      if (nnParent->left == nextNode) {
        nnParent->left = nnRchild;
      } else {
        nnParent->right = nnRchild;
      }
      if (nnRchild != nullptr) {
        nnRchild->parent = nnParent;
      }
      nextNode->right = node->right;
      if (nextNode->right != nullptr) {
        nextNode->right->parent = nextNode;
      }
    }

    BSTNode* nodeParent = node->parent;
    if (nodeParent == nullptr) {
      root = nextNode;
    } else if (nodeParent->left == node) {
      nodeParent->left = nextNode;
    } else {
      nodeParent->right = nextNode;
    }
    nextNode->parent = nodeParent;

    nextNode->left = node->left;
    if (nextNode->left != nullptr) {
      nextNode->left->parent = nextNode;
    }

    delete node;
    sz--;
    curr = nullptr;
    return result;
  }

  // =========================================================================

  /**
   * Returns a pointer to the root node of the `BSTMap`. For autograder testing
   * purposes only.
   */
  void* getRoot() const {
    return this->root;
  }
};
