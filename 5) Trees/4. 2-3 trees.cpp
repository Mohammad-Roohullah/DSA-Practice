#include <iostream>
using namespace std;

class Node{
	
	public:
	
    int keys[2];
    Node* children[3];
    int num_of_keys;

    Node(){
        num_of_keys = 0;
        children[0] = children[1] = children[2] = NULL;
    }
};

class TwoThreeTree {
public:
    Node* root;

    TwoThreeTree() {
        root = new Node();
    }

    // Split a full child into two nodes and move the middle key to the parent
    void split(Node* parent, int index) {
        Node* child = parent->children[index];
        Node* newChild = new Node();

        // Move the second key of the child to the parent
        parent->keys[index] = child->keys[1];
        parent->num_of_keys++;

        // Move the second child of the child to the new child
        newChild->keys[0] = child->keys[1];
        newChild->num_of_keys = 1;

        if (child->num_of_keys == 2) {
            newChild->children[0] = child->children[2];
            child->num_of_keys = 1; // Decrement the number of keys in the original child
            child->children[2] = NULL;
        }

        parent->children[index + 1] = newChild; // Assign the new child to the parent
    }

    // Insert a key into a node that is not full
    void insert_non_full(Node* node, int key) {
        int i = node->num_of_keys - 1;

        if (node->children[0] == NULL) { // Leaf node
            while (i >= 0 && key < node->keys[i]) {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = key;
            node->num_of_keys++;
        } else { // Internal node
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }
            i++;

            if (node->children[i]->num_of_keys == 2) {
                split(node, i);
                if (key > node->keys[i]) {
                    i++;
                }
            }

            insert_non_full(node->children[i], key);
        }
    }

    // Insert a key into the tree
    void insert(int key) {
        if (root->num_of_keys == 2) { // Root is full
            Node* newRoot = new Node();
            newRoot->children[0] = root;
            split(newRoot, 0);
            root = newRoot;
        }

        insert_non_full(root, key);
    }

    // Search for a key in the tree
    bool search(Node* node, int key) {
        if (node == NULL) {
            return false;
        }

        int i = 0;
        while (i < node->num_of_keys && key > node->keys[i]) {
            i++;
        }

        if (i < node->num_of_keys && key == node->keys[i]) {
            return true;
        }

        return search(node->children[i], key); // Search in the appropriate child
    }

    bool search(int key) {
        return search(root, key);
    }

    // Find the minimum key in a node
    int find_min(Node* node) {
        while (node->children[0] != NULL) {
            node = node->children[0];
        }
        return node->keys[0];
    }

    // Remove a key from a non-full node
    void remove_from_non_full(Node* node, int key) {
        int idx = 0;
        while (idx < node->num_of_keys && node->keys[idx] < key) {
            idx++;
        }

        if (idx < node->num_of_keys && node->keys[idx] == key) { // Key found
            if (node->children[0] == NULL) { // Leaf node
                for (int i = idx + 1; i < node->num_of_keys; i++) {
                    node->keys[i - 1] = node->keys[i];
                }
                node->num_of_keys--;
            } else { // Internal node
                int k = node->keys[idx];

                if (node->children[idx]->num_of_keys >= 1) {
                    int pred = find_min(node->children[idx]);
                    node->keys[idx] = pred;
                    remove_from_non_full(node->children[idx], pred);
                } else if (node->children[idx + 1]->num_of_keys >= 1) {
                    int succ = node->children[idx + 1]->keys[0];
                    node->keys[idx] = succ;
                    remove_from_non_full(node->children[idx + 1], succ);
                } else {
                    merge(node, idx);
                    remove_from_non_full(node->children[idx], k);
                }
            }
        } else { // Key not found
            if (node->children[0] == NULL) {
                cout << "The key " << key << " is not found in the tree." << endl;
                return;
            }

            bool isLastChild = (idx == node->num_of_keys);
            if (node->children[idx]->num_of_keys < 1) {
                fill(node, idx);
            }
            if (isLastChild && idx > node->num_of_keys) {
                remove_from_non_full(node->children[idx - 1], key);
            } else {
                remove_from_non_full(node->children[idx], key);
            }
        }
    }

    // Merge two children
    void merge(Node* parent, int idx) {
        Node* child = parent->children[idx];
        Node* sibling = parent->children[idx + 1];

        child->keys[1] = parent->keys[idx];
        child->num_of_keys++;

        for (int i = 0; i < sibling->num_of_keys; i++) {
            child->keys[child->num_of_keys + i] = sibling->keys[i];
        }

        if (child->children[0] != NULL) {
            for (int i = 0; i <= sibling->num_of_keys; i++) {
                child->children[child->num_of_keys + i] = sibling->children[i];
            }
        }

        for (int i = idx + 1; i < parent->num_of_keys; i++) {
            parent->keys[i - 1] = parent->keys[i];
        }
        for (int i = idx + 2; i <= parent->num_of_keys; i++) {
            parent->children[i - 1] = parent->children[i];
        }

        child->num_of_keys += sibling->num_of_keys + 1;
        parent->num_of_keys--;

        delete sibling; // Deallocate memory for the merged sibling
    }

    // Fill the node by borrowing keys from siblings
    void fill(Node* parent, int idx) {
        if (idx != 0 && parent->children[idx - 1]->num_of_keys >= 1) {
            Node* child = parent->children[idx];
            Node* sibling = parent->children[idx - 1];

            for (int i = child->num_of_keys - 1; i >= 0; i--) {
                child->keys[i + 1] = child->keys[i];
            }

            if (child->children[0] != NULL) {
                for (int i = child->num_of_keys; i >= 0; i--) {
                    child->children[i + 1] = child->children[i];
                }
                child->children[0] = sibling->children[sibling->num_of_keys];
            }

            child->keys[0] = parent->keys[idx - 1];
            parent->keys[idx - 1] = sibling->keys[sibling->num_of_keys - 1];

            child->num_of_keys++;
            sibling->num_of_keys--;
        } else if (idx != parent->num_of_keys && parent->children[idx + 1]->num_of_keys >= 1) {
            Node* child = parent->children[idx];
            Node* sibling = parent->children[idx + 1];

            child->keys[child->num_of_keys] = parent->keys[idx];
            parent->keys[idx] = sibling->keys[0];

            for (int i = 0; i < sibling->num_of_keys - 1; i++) {
                sibling->keys[i] = sibling->keys[i + 1];
            }

            if (sibling->children[0] != NULL) {
                child->children[child->num_of_keys] = sibling->children[0];
                sibling->children[0] = sibling->children[1];
            }

            child->num_of_keys++;
            sibling->num_of_keys--;
        } else {
            if (idx != parent->num_of_keys) {
                merge(parent, idx);
            } else {
                merge(parent, idx - 1);
            }
        }
    }

    // Remove a key from the tree
    void remove(int key) {
        if (root == NULL) {
            cout << "The tree is empty." << endl;
            return;
        }

        remove_from_non_full(root, key);

        if (root->num_of_keys == 0) {
            Node* oldRoot = root;
            root = (root->children[0] != NULL) ? root->children[0] : NULL;
            delete oldRoot;
        }
    }

    // Display the 2-3 Tree structure
    void display_two_three(Node* node, int level = 0) {
        if (node == NULL) {
            return;
        }

        for (int i = 0; i < level; i++) {
            cout << "  ";
        }

        for (int i = 0; i < node->num_of_keys; i++) {
            cout << node->keys[i] << " ";
        }
        cout << endl;

        for (int i = 0; i <= node->num_of_keys; i++) {
            display_two_three(node->children[i], level + 1);
        }
    }

    void display() {
        display_two_three(root);
    }
};

int main() {
    TwoThreeTree tree;

    // Inserting elements
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(6);
    tree.insert(12);
    tree.insert(30);
    tree.insert(25);

    // Display tree structure
    cout << "2-3 Tree structure:" << endl;
    tree.display();

    // Searching for a key
    cout << "Search for 12: " << (tree.search(12) ? "Found" : "Not Found") << endl;
    cout << "Search for 7: " << (tree.search(7) ? "Found" : "Not Found") << endl;

    // Removing a key
    tree.remove(12);
    cout << "2-3 Tree structure after removing 12:" << endl;
    tree.display();

    return 0;
}

