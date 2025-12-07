#include<iostream>
#include<vector>
using namespace std;
class BST {
public:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int val) : data(val), left(nullptr), right(nullptr) {}
    };
    Node* root;

    BST() { root = nullptr; }

    void insert(int val) {
        root = insertHelper(root, val);
    }

    Node* insertHelper(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data) node->left = insertHelper(node->left, val);
        else node->right = insertHelper(node->right, val);
        return node;
    }

    void printAllPaths() {
        int path[100]; 
        printPathsHelper(root, path, 0);
    }

private:
    void printPathsHelper(Node* node, int path[], int pathLen) {
        if (!node) return;

        path[pathLen] = node->data;
        pathLen++;

        if (!node->left && !node->right) {
            for (int i = 0; i < pathLen; i++) {
                cout << path[i];
                if (i != pathLen - 1) cout << " -> ";
            }
            cout << endl;
        }
        else {

            printPathsHelper(node->left, path, pathLen);
            printPathsHelper(node->right, path, pathLen);
        }
    }
    //   void doubleTreeHelper(BSTNode* node) {
    //     if (!node) return;

    //     // Step 1: Duplicate this node
    //     BSTNode* duplicate = new BSTNode(node->data);

    //     // Step 2: Insert duplicate as left child
    //     duplicate->left = node->left;
    //     node->left = duplicate;

    //     // Step 3: Recurse on the **original left child** (which is now duplicate->left)
    //     doubleTreeHelper(duplicate->left);

    //     // Step 4: Recurse on right child
    //     doubleTreeHelper(node->right);
    // }
};
int main() {
    BST tree;

    tree.insert(50);
    tree.insert(40);
    tree.insert(25);
    tree.insert(75);
    tree.insert(65);
    tree.insert(80);

    cout << "Root-to-leaf paths of the BST are:\n";
    tree.printAllPaths();

    return 0;
}
