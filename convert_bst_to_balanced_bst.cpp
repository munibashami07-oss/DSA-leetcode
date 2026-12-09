
#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    // Insert into BST
    Node* insert(Node* root, int value) {
        if (root == NULL) {
            return new Node(value);
        }

        if (value < root->data) {
            root->left = insert(root->left, value);
        }
        else {
            root->right = insert(root->right, value);
        }

        return root;
    }

    // Step 1: Store inorder traversal
    void inorder(Node* root, vector<int>& arr) {
        if (root == NULL) {
            return;
        }

        inorder(root->left, arr);

        arr.push_back(root->data);

        inorder(root->right, arr);
    }

    // Step 2: Build balanced BST
    Node* buildBalanced(vector<int>& arr, int start, int end) {

        if (start > end) {
            return NULL;
        }

        int mid = start + (end - start) / 2;

        Node* newNode = new Node(arr[mid]);

        newNode->left = buildBalanced(arr, start, mid - 1);

        newNode->right = buildBalanced(arr, mid + 1, end);

        return newNode;
    }

    // Convert BST into balanced BST
    void balanceBST() {

        vector<int> arr;

        inorder(root, arr);

        root = buildBalanced(arr, 0, arr.size() - 1);
    }

    // Display inorder
    void display(Node* root) {
        if (root == NULL) {
            return;
        }

        display(root->left);

        cout << root->data << " ";

        display(root->right);
    }
};

int main() {

    BST tree;

    tree.root = tree.insert(tree.root, 10);
    tree.root = tree.insert(tree.root, 20);
    tree.root = tree.insert(tree.root, 30);
    tree.root = tree.insert(tree.root, 40);
    tree.root = tree.insert(tree.root, 50);
    tree.root = tree.insert(tree.root, 60);
    tree.root = tree.insert(tree.root, 70);

    cout << "Before balancing (Inorder): ";
    tree.display(tree.root);

    tree.balanceBST();

    cout << "\nAfter balancing (Inorder): ";
    tree.display(tree.root);

    return 0;
}
