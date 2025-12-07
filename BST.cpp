#include <iostream>
using namespace std;
#include<vector>
template <typename T>
class Node
{
public:
    T data;
    Node<T> *left;
    Node<T> *right;
    Node(T val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};
template <typename T>
class BST
{
public:
    Node<T> *root;
    BST()
    {
        root = nullptr;
    }
    void insert(T value)
    {
        if (root == NULL)
        {
            root = new Node<T>(value);
            return;
        }
        Node<T> *p = root;
        Node<T> *parent = root;
        while (p != NULL)
        {
            if (p->data > value)
            {
                parent = p;
                p = p->left;
            }
            else
            {
                parent = p;
                p = p->right;
            }
        }
        if (value > parent->data)
        {
            parent->right = new Node<T>(value);
            return;
        }
        else
        {
            parent->left = new Node<T>(value);
            return;
        }
    }
    void Inorder(Node<T> *r)
    {
        if (r == NULL)
            return;
        Inorder(r->left);
        cout << r->data << " ";
        return Inorder(r->right);
    }
    void preorder(Node<T> *v)
    {
        if (v == NULL)
            return;
        cout << v->data << " ";
        preorder(v->left);

        return preorder(v->right);
    }
    void postorder(Node<T> *r)
    {
        if (r == NULL)
            return;
        postorder(r->left);
        postorder(r->right);
        cout << r->data << " ";
    }
    bool search(T value)
    {
        bool f;
        Node<T> *p = root;
        if (value < p->data)
            f = helper_search(p->left, value);
        if (value > p->data)
            f = helper_search(p->right, value);
        return f;
    }
       bool helper_search(Node<T>* p, T v) 
       {
    if (p == nullptr) return false;
    if (p->data == v) return true;
    if (v < p->data) 
        return helper_search(p->left, v);
    else
        return helper_search(p->right, v);

    }
void remove(T value)
{
    Node<T>* p = root;
    Node<T>* parent = nullptr;
    while (p != nullptr && p->data != value)
    {
        parent = p;
        if (value < p->data)
            p = p->left;
        else
            p = p->right;
    }

    if (p == nullptr) return; 

    if (p->left == nullptr && p->right == nullptr)
    {
        if (parent == nullptr)   
            root = nullptr;
        else if (parent->left == p)
            parent->left = nullptr;
        else
            parent->right = nullptr;

        delete p;
        return;
    }

    if ((p->left == nullptr && p->right != nullptr) ||
        (p->left != nullptr && p->right == nullptr))
    {
        Node<T>* child = (p->left != nullptr) ? p->left : p->right;

        if (parent == nullptr)   
            root = child;
        else if (parent->left == p)
            parent->left = child;
        else
            parent->right = child;

        delete p;
        return;
    }

    Node<T>* succParent = p;
    Node<T>* succ = p->right;

    while (succ->left != nullptr)
    {
        succParent = succ;
        succ = succ->left;
    }


    p->data = succ->data;
    if (succParent->left == succ)
        succParent->left = succ->right;
    else
        succParent->right = succ->right;

    delete succ;
}
Node<T>* findNode(Node<T>* address, T value)
{
    if (address == nullptr) return nullptr;
    if (address->data == value) return address;

    Node<T>* leftResult = findNode(address->left, value);
    if (leftResult) return leftResult;

    return findNode(address->right, value);
}



int successor(T value)
{
    Node<T>* r = findNode(root, value);
    if (r == nullptr) return -1;  

    if (r->right != nullptr)
    {
        Node<T>* p = r->right;
        while (p->left != nullptr)
            p = p->left;

        return p->data;
    }
    Node<T>* succ = nullptr;
    Node<T>* curr = root;

    while (curr != nullptr)
    {
        if (value < curr->data)
        {
            succ = curr;
            curr = curr->left;
        }
        else if (value > curr->data)
        {
            curr = curr->right;
        }
        else break;
    }

    return (succ ? succ->data : -1);
}
Node<T>* findminimum(Node<T>* r)
{
if(r->left==nullptr)
{
    return r;
}
return findminimum(r->left);
}
Node<T>* findmaximum(Node<T>* r)
{
if(r->right==nullptr)
{
    return r;
}
return findmaximum(r->right);
}
Node<T>*InorderSuccessor(Node<T>* r)
{
    if(r == nullptr)
        return nullptr;

    if(r->right != nullptr)
    {
        Node<T>* p = r->right;
        while(p->left != nullptr)
            p = p->left;

        return p;
    }
    else
    {
        return nullptr;
    }
}

Node<T>* InorderPredecessor(Node<T>* r)
{
    if(r == nullptr)
        return nullptr;

    if(r->left != nullptr)
    {
        Node<T>* p = r->left;
        while(p->right != nullptr)
            p = p->right;

        return p;
    }
    else
    {
        return nullptr;
    }
}
void Kth_Smallest_Element(Node<T>* r ,int k){
    static int count=0;
    if(r==nullptr){
        return;
    }
    Kth_Smallest_Element(r->left,k);
    count++;
    if(count==k){
        cout<<r->data<<endl;
       return;
    }

    return Kth_Smallest_Element(r->right,k);
   
}
Node<T>* sortedArrayToBST(vector<int>& nums) 
    {
        int start=0;
        int end=nums.size()-1;
        Node<T>* t=helper_function(nums,start,end);
    
        return t;
    }

Node<T>* helper_function(vector<int>&nums,int start,int end)
{
    if(start>end)return nullptr;
    int mid=start+(end-start)/2;
    Node<T>* root=new Node<T>(nums[mid]);
    root->left=helper_function(nums,start,mid-1);
    root->right=helper_function(nums,mid+1,end);
        cout<<root->data<<"   ";
    return root;
}
//
friend ostream& operator<<(ostream& out, const BST<T>& tree)
{
    tree.printInorder(out, tree.root);
    return out;
}
void printInorder(ostream& out, Node<T>* r) const
{
    if (r == nullptr) return;
    printInorder(out, r->left);
    out << r->data << " ";
    printInorder(out, r->right);
}

//
~BST() 
{
    destroyTree(root);
}

void destroyTree(Node<T>* r)
{
    if (r == nullptr) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}


};
int main()
{
    BST<int> h;
    h.insert(3);
    h.insert(2);
    h.insert(1);
    h.insert(5);
    h.insert(6);
    h.insert(4);
    h.insert(10);
    cout << "-----Inorder ------ :" << endl;
    h.Inorder(h.root);
    cout << endl;
    cout << "-----Preorder ------ :" << endl;
    h.preorder(h.root);
    cout << endl;
    cout << "-----Postorder ----- :" << endl;
    h.postorder(h.root);
    cout << endl;
    cout << "-----Searching ------ :" << endl;
    cout << h.search(6) << " " << endl;
    cout<<"-------Removeing ------- :"<<endl;
    h.remove(10);
    h.Inorder(h.root);
    cout<<endl;
    h.remove(4);
    h.Inorder(h.root);
    cout<<endl;
    cout<<"-------Minimum -------- :"<<endl;
    Node<int>* minNode=h.findminimum(h.root);
    if(minNode!=nullptr){
        cout<<minNode->data<<endl;
    }
    else{
        cout<<"Tree is empty  "<<endl;
    }
    cout<<endl;
    cout<<"-------Maximum --------- :"<<endl;
    cout<<h.findmaximum(h.root)->data<<endl; 
    cout<<endl;
    cout<<"----- Inorder Successor -------- :"<<endl;
    cout<<h.InorderSuccessor(h.root)->data<<endl;
    cout<<endl;
    cout<<"------ Inorder Predecessor------- :"<<endl;
    cout<<h.InorderPredecessor(h.root)->data<<" "<<endl;
    cout<<endl;
    cout<<"------Kth_Smallest_Element------ :"<<endl;
    h.Kth_Smallest_Element(h.root,3);
    cout<<endl;
    cout<<"------Sorted To BST------ :"<<endl;
    vector<int>nums={5,6,7,2,2,4,1};
    h.sortedArrayToBST(nums)->data;
    
    return 0;
}