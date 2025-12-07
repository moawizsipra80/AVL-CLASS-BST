#include <iostream>
#include<vector>
using namespace std;

class AVLNode {
public:
    int data;
    int height;
    AVLNode *left, *right;

    AVLNode(int d){
        data = d;
        height = 1;
        left = right = nullptr;
    }
};

class AVLTree {
public:
    AVLNode *root;

    AVLTree(){
        root = nullptr;
    }


    int height(AVLNode* r)
    
    {
        if(r == nullptr) return 0;
        return 1+max(height(r->left),height(r->right));
        // return r->height;
    }

    int getBalance(AVLNode* r){
        return height(r->left) - height(r->right);
    }

    AVLNode *LL(AVLNode *child, AVLNode *parent)
    {
        AVLNode *temp = child->right;
        child->right = parent;
        parent->left = temp;

        parent->height = 1 + max(height(parent->left), height(parent->right));
        child->height  = 1 + max(height(child->left),  height(child->right));
        return child;
    }

    AVLNode *RR(AVLNode *child, AVLNode *parent){
        AVLNode *temp = child->left;
        child->left = parent;
        parent->right = temp;

        parent->height = 1 + max(height(parent->left), height(parent->right));
        child->height  = 1 + max(height(child->left),  height(child->right));
        return child;
    }

    AVLNode* insert_helper(AVLNode* node, int value){
        if(node == nullptr){
            cout << "Inserted\n";
            return new AVLNode(value);
        }

        if(value < node->data)
            node->left = insert_helper(node->left, value);
        else if(value > node->data)
            node->right = insert_helper(node->right, value);
        else
            return node;

        node->height = 1 + max(height(node->left), height(node->right));

        return doRotation(node);
    }

    void insert(int v){
        root = insert_helper(root, v);
    }

    AVLNode* doRotation(AVLNode* node){
        int balance = getBalance(node);

        //  LL
        if(balance > 1 && getBalance(node->left) >= 0)
            return LL(node->left, node);

        // LR
        if(balance > 1 && getBalance(node->left) < 0){
            node->left = RR(node->left->right, node->left);
            return LL(node->left, node);
        }

        //  RR
        if(balance < -1 && getBalance(node->right) <= 0)
            return RR(node->right, node);

        // RL
        if(balance < -1 && getBalance(node->right) > 0)
        {
            node->right = LL(node->right->left, node->right);
            return RR(node->right, node);
        }

        return node;
    }

    AVLNode* findLeftMost(AVLNode* r)
    {
        while(r->left) r = r->left;
        return r;
    }

    AVLNode* removeNode(AVLNode* node, int key)
    {
        if(node == nullptr) return nullptr;

        if(key < node->data)
            node->left = removeNode(node->left, key);
        else if(key > node->data)
            node->right = removeNode(node->right, key);
        else {

            if(node->left == nullptr){
                AVLNode* r = node->right;
                delete node;
                return r;
            }
            else if(node->right == nullptr){
                AVLNode* l = node->left;
                delete node;
                return l;
            }

            AVLNode* rep = findLeftMost(node->right);
            node->data = rep->data;
            node->right = removeNode(node->right, rep->data);
        }

        node->height = 1 + max(height(node->left), height(node->right));
        return doRotation(node);
    }

    void remove(int key)
    {
        root = removeNode(root, key);
    }
    void Inorder(AVLNode* r){
        if(!r) return;
        Inorder(r->left);
        cout << r->data << " " << r->height << "\n";
        Inorder(r->right);
    }
bool helper_search(int value, AVLNode *t) {
    if (!t) return false;

    if (t->data == value) {
        cout << "Found: " << t->data << "   " << t->height << endl;
        return true;
    }

    if (value < t->data)
        return helper_search(value, t->left);
    else
        return helper_search(value, t->right);
}

bool search(int value) 
{

    return helper_search(value, root);
}
int countNodes (AVLNode* p)
    {   
        if (p==nullptr)
        {
            return 0;
        }
        return 1+countNodes(p->left)+countNodes(p->right);
    }
//     void construct_from_traversals(vector<int>&in1,vector<int>&pr3)
// {
// int size=pr3.size();
// int h=size;
// AVLNode* root=pr3[h];

// }
//}
};

int main()
{
    AVLTree t;
    vector<int> in1 = {1, 2, 3, 4, 5, 6};
 vector<int> pre1 = {3, 1, 2, 5, 4, 6};
    t.insert(100);
    t.insert(90);
    t.insert(80);
    t.insert(70);
    t.insert(85);
    t.insert(95);
    t.insert(110);

    cout << "Before delete";
    t.Inorder(t.root);

    cout << "Deleting 70";
    t.remove(70);

    cout << "After delete";
    t.Inorder(t.root);
}
