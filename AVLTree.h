
#ifndef AVLTREE_H
#define AVLTREE_H

#include "Contact.h"
#include <string>
#include <vector>

using namespace std;

struct AVLNode {
  Contact contact; // The contact stored in this node
  AVLNode *left;   // Pointer to left child
  AVLNode *right;  // Pointer to right child
  int height;      // Height of this node in the tree

  // Constructor: creates a new leaf node with the given contact
  AVLNode(const Contact &c)
      : contact(c), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
  AVLNode *root; // Pointer to the root of the tree

  // --- Helper functions (private, recursive) ---

  // Get the height of a node (returns 0 for nullptr)
  int getHeight(AVLNode *node) const;

  // Calculate the balance factor of a node
  // Balance Factor = height(left) - height(right)
  // If BF > 1  => left-heavy  (needs right or left-right rotation)
  // If BF < -1 => right-heavy (needs left or right-left rotation)
  int getBalanceFactor(AVLNode *node) const;

  // Update the height of a node based on its children's heights
  void updateHeight(AVLNode *node);

  AVLNode *rightRotate(AVLNode *y);

  AVLNode *leftRotate(AVLNode *x);

  // Balance a node after insertion or deletion
  // Applies the appropriate rotation(s) based on the balance factor
  AVLNode *balance(AVLNode *node);

  // Recursive insert: inserts a contact into the subtree rooted at 'node'
  // Returns the new root of the subtree after insertion and balancing
  AVLNode *insert(AVLNode *node, const Contact &contact, bool &success);

  // Find the node with the smallest key in a subtree (leftmost node)
  // Used during deletion to find the in-order successor
  AVLNode *findMin(AVLNode *node) const;

  // Recursive delete: removes the node with the given name
  // Returns the new root of the subtree after deletion and balancing
  AVLNode *deleteNode(AVLNode *node, const string &name, bool &success);

  // Recursive search: finds the node with the given name
  AVLNode *search(AVLNode *node, const string &name) const;

  // In-order traversal: visits nodes in alphabetical order (left, root, right)
  void inOrderTraversal(AVLNode *node) const;

  // Collect all contacts into a vector (in-order) - used for file saving
  void collectContacts(AVLNode *node, vector<Contact> &contacts) const;

  // Recursively delete all nodes to free memory
  void destroyTree(AVLNode *node);

  // Helper to convert a string to lowercase for case-insensitive comparison
  string toLower(const string &str) const;

public:
  // Constructor: creates an empty AVL Tree
  AVLTree();

  // Destructor: frees all dynamically allocated nodes
  ~AVLTree();

  // --- Public Interface ---

  // Insert a new contact. Returns true if successful, false if duplicate.
  bool insert(const Contact &contact);

  // Delete a contact by name. Returns true if found and deleted.
  bool remove(const string &name);

  // Search for a contact by name. Returns pointer to the Contact if found,
  // nullptr otherwise.
  Contact *search(const string &name) const;

  // Display all contacts in alphabetical order (in-order traversal)
  void displayAll() const;

  // Get all contacts as a vector (for file saving)
  vector<Contact> getAllContacts() const;

  // Check if the tree is empty
  bool isEmpty() const;
};

#endif // AVLTREE_H
