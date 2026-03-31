#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int left;
    int right;
    int depth;
};

vector<Node> tree;
vector<int> inorder_result;

void calculate_depths(int node, int depth) {
    if (node == -1) return;
    tree[node].depth = depth;
    calculate_depths(tree[node].left, depth + 1);
    calculate_depths(tree[node].right, depth + 1);
}

void swap_at_depth_multiples(int k) {
    for (int i = 1; i < tree.size(); i++) {
        if (tree[i].depth % k == 0) {
            swap(tree[i].left, tree[i].right);
        }
    }
}

void inorder_traversal(int node) {
    if (node == -1) return;
    inorder_traversal(tree[node].left);
    inorder_result.push_back(node);
    inorder_traversal(tree[node].right);
}

int main() {
    int n;
    cin >> n;

    // Initialize tree (1-indexed, so size n+1)
    tree.resize(n + 1);

    for (int i = 1; i <= n; i++) {
        int a, b;
        cin >> a >> b;
        tree[i].left = a;
        tree[i].right = b;
        tree[i].depth = 0;
    }

    // Calculate depths starting from root (node 1)
    calculate_depths(1, 1);

    int t;
    cin >> t;

    for (int i = 0; i < t; i++) {
        int k;
        cin >> k;

        // Swap nodes at depths that are multiples of k
        swap_at_depth_multiples(k);

        // Perform inorder traversal
        inorder_result.clear();
        inorder_traversal(1);

        // Output result
        for (int j = 0; j < inorder_result.size(); j++) {
            cout << inorder_result[j];
            if (j < inorder_result.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
