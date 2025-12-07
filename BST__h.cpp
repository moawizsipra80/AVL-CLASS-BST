bool isValidBST()
{
    return validate(root, LONG_MIN, LONG_MAX);
}

bool validate(Node<T>* r, long minVal, long maxVal)
{
    if (r == nullptr) return true;

    if (r->data <= minVal || r->data >= maxVal)
        return false;

    return validate(r->left, minVal, r->data) &&
           validate(r->right, r->data, maxVal);
}


lowest common ancestor

Node<T>* LCA(Node<T>* r, T a, T b)
{
    if (!r) return nullptr;

    if (a < r->data && b < r->data)
        return LCA(r->left, a, b);

    if (a > r->data && b > r->data)
        return LCA(r->right, a, b);

    return r;
}



int height(Node<T>* r)
{
    if (r == nullptr) return -1;
    return 1 + max(height(r->left), height(r->right));
}



int countNodes(Node<T>* r)
{
    if (r == nullptr) return 0;
    return 1 + countNodes(r->left) + countNodes(r->right);
}






Node<T>* sortedArrayToBST(vector<int>& nums)
{
    sort(nums.begin(), nums.end());
    return buildBST(nums, 0, nums.size()-1);
}

Node<T>* buildBST(vector<int>& nums, int s, int e)
{
    if (s > e) return nullptr;

    int mid = (s+e)/2;
    Node<T>* root = new Node<T>(nums[mid]);

    root->left = buildBST(nums, s, mid-1);
    root->right = buildBST(nums, mid+1, e);

    return root;
}
