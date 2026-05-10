

#include "AVLTree.h"
#include <algorithm>
#include <iostream>

// Constructor & Destructor

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() { destroyTree(root); }

// Private Helper Functions

// Convert string to lowercase for case-insensitive comparison
string AVLTree::toLower(const string &str) const {
  string result = str;
  for (int i = 0; i < result.length(); i++) {
    result[i] = tolower(result[i]);
  }
  return result;
}

// Returns the height of a node; 0 if the node is null
int AVLTree::getHeight(AVLNode *node) const {
  if (node == nullptr)
    return 0;
  return node->height;
}

// Calculates the balance factor of a node

int AVLTree::getBalanceFactor(AVLNode *node) const {
  if (node == nullptr)
    return 0;
  return getHeight(node->left) - getHeight(node->right);
}

// Recalculates the height of a node based on children
void AVLTree::updateHeight(AVLNode *node) {
  if (node != nullptr) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
  }
}

// AVL Rotation Operations

AVLNode *AVLTree::rightRotate(AVLNode *y) {
  AVLNode *x = y->left;   // x is y's left child
  AVLNode *T2 = x->right; // T2 is x's right subtree

  // Perform the rotation
  x->right = y; // y becomes x's right child
  y->left = T2; // T2 becomes y's left child

  // Update heights (y first since it's now lower in the tree)
  updateHeight(y);
  updateHeight(x);

  // x is now the new root of this subtree
  return x;
}

AVLNode *AVLTree::leftRotate(AVLNode *x) {
  AVLNode *y = x->right; // y is x's right child
  AVLNode *T2 = y->left; // T2 is y's left subtree

  // Perform the rotation
  y->left = x;   // x becomes y's left child
  x->right = T2; // T2 becomes x's right child

  // Update heights (x first since it's now lower in the tree)
  updateHeight(x);
  updateHeight(y);

  // y is now the new root of this subtree
  return y;
}

AVLNode *AVLTree::balance(AVLNode *node) {
  if (node == nullptr)
    return nullptr;

  updateHeight(node);

  int bf = getBalanceFactor(node);

  // Case 1: Left-Left (LL) - single right rotation
  if (bf > 1 && getBalanceFactor(node->left) >= 0) {
    return rightRotate(node);
  }

  // Case 2: Left-Right (LR) - double rotation
  // First rotate left child to the left, then rotate node to the right
  if (bf > 1 && getBalanceFactor(node->left) < 0) {
    node->left = leftRotate(node->left);
    return rightRotate(node);
  }

  // Case 3: Right-Right (RR) - single left rotation
  if (bf < -1 && getBalanceFactor(node->right) <= 0) {
    return leftRotate(node);
  }

  // Case 4: Right-Left (RL) - double rotation
  // First rotate right child to the right, then rotate node to the left
  if (bf < -1 && getBalanceFactor(node->right) > 0) {
    node->right = rightRotate(node->right);
    return leftRotate(node);
  }

  // Node is already balanced, no rotation needed
  return node;
}

// =============================================
// Insertion
// =============================================

AVLNode *AVLTree::insert(AVLNode *node, const Contact &contact, bool &success) {
  // Base case: found the insertion point
  if (node == nullptr) {
    success = true;
    return new AVLNode(contact);
  }

  // Compare names (case-insensitive)
  string newName = toLower(contact.getName());
  string nodeName = toLower(node->contact.getName());

  if (newName < nodeName) {
    // Go left if the new name is smaller
    node->left = insert(node->left, contact, success);
  } else if (newName > nodeName) {
    // Go right if the new name is larger
    node->right = insert(node->right, contact, success);
  } else {
    // Duplicate name found - do not insert
    success = false;
    return node;
  }

  // Balance the node and return the (possibly new) root
  return balance(node);
}

// Deletion

// Find the node with the smallest value (leftmost node)
// Used to find the in-order successor during deletion
AVLNode *AVLTree::findMin(AVLNode *node) const {
  AVLNode *current = node;
  while (current->left != nullptr) {
    current = current->left;
  }
  return current;
}

AVLNode *AVLTree::deleteNode(AVLNode *node, const string &name, bool &success) {
  // Base case: node not found
  if (node == nullptr) {
    success = false;
    return nullptr;
  }

  string targetName = toLower(name);
  string nodeName = toLower(node->contact.getName());

  if (targetName < nodeName) {
    // Target is in the left subtree
    node->left = deleteNode(node->left, name, success);
  } else if (targetName > nodeName) {
    // Target is in the right subtree
    node->right = deleteNode(node->right, name, success);
  } else {
    // Found the node to delete!
    success = true;

    // Case a & b: Node has zero or one child
    if (node->left == nullptr || node->right == nullptr) {
      AVLNode *child = (node->left != nullptr) ? node->left : node->right;

      if (child == nullptr) {
        // No children (leaf node) - just delete
        delete node;
        return nullptr;
      } else {
        // One child - replace node with its child
        AVLNode *toDelete = node;
        node = child;
        delete toDelete;
      }
    } else {
      // Case c: Node has two children
      // Find the in-order successor (smallest in right subtree)
      AVLNode *successor = findMin(node->right);

      // Copy the successor's contact data into this node
      node->contact = successor->contact;

      // Delete the successor from the right subtree
      bool temp = false;
      node->right = deleteNode(node->right, successor->contact.getName(), temp);
    }
  }

  // Rebalance the current node
  return balance(node);
}

// =============================================
// Search
// =============================================

// Recursive search: returns the node with the matching name, or nullptr
AVLNode *AVLTree::search(AVLNode *node, const string &name) const {
  if (node == nullptr)
    return nullptr;

  string targetName = toLower(name);
  string nodeName = toLower(node->contact.getName());

  if (targetName < nodeName) {
    return search(node->left, name); // Search left subtree
  } else if (targetName > nodeName) {
    return search(node->right, name); // Search right subtree
  } else {
    return node; // Found it!
  }
}

// =============================================
// Traversal
// =============================================

// In-order traversal: Left -> Root -> Right
// This visits nodes in alphabetical (sorted) order
void AVLTree::inOrderTraversal(AVLNode *node) const {
  if (node == nullptr)
    return;

  inOrderTraversal(node->left); // Visit left subtree

  // Display this contact with a separator
  cout << "  +---------------------------------+" << endl;
  node->contact.display();

  inOrderTraversal(node->right); // Visit right subtree
}

// Collect all contacts into a vector using in-order traversal
void AVLTree::collectContacts(AVLNode *node, vector<Contact> &contacts) const {
  if (node == nullptr)
    return;

  collectContacts(node->left, contacts);
  contacts.push_back(node->contact);
  collectContacts(node->right, contacts);
}

// =============================================
// distructor function
// =============================================

// Post-order traversal to delete all nodes
void AVLTree::destroyTree(AVLNode *node) {
  if (node == nullptr)
    return;

  destroyTree(node->left);  // Delete left subtree
  destroyTree(node->right); // Delete right subtree
  delete node;              // Delete current node
}

// =============================================
// Public Interface
// =============================================

bool AVLTree::insert(const Contact &contact) {
  bool success = false;
  root = insert(root, contact, success);
  return success;
}

bool AVLTree::remove(const string &name) {
  bool success = false;
  root = deleteNode(root, name, success);
  return success;
}

Contact *AVLTree::search(const string &name) const {
  AVLNode *result = search(root, name);
  if (result != nullptr) {
    return &(result->contact);
  }
  return nullptr;
}

void AVLTree::displayAll() const {
  if (root == nullptr) {
    cout << "  No contacts to display." << endl;
    return;
  }
  inOrderTraversal(root);
  cout << "  +---------------------------------+" << endl;
}

vector<Contact> AVLTree::getAllContacts() const {
  vector<Contact> contacts;
  collectContacts(root, contacts);
  return contacts;
}

bool AVLTree::isEmpty() const { return root == nullptr; }
