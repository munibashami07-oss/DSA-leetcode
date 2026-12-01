// . Create a Node class with int data, Node* left, and Node* right.
// 2. Create a constructor that initializes data and sets left and right to NULL.
// 3. Manually create the tree shown above using new.
// 4. Write a visit(Node* node) function that prints node->data.
// 5. Implement recursive preorder traversal.
// AI-234 Data Structures
// 6. Implement recursive inorder traversal.
// 7. Implement recursive postorder traversal.
// 8. Create a menu that repeatedly asks the user which traversal to perform.
// 9. Exit the program only when the user chooses the exit option.

#include <iostream>
using namespace std;
class Node {
public:
    int data;
    Node* left;
    Node* right;
    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};
void visit(Node* node) {
    cout << node->data << " ";
}

void preorder(Node* root) {
    if (root == NULL)
        return;

    visit(root);
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    visit(root);
    inorder(root->right);
}
void postorder(Node* root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    visit(root);
}

int main() {
    Node* root = new Node(10);

    root->left = new Node(20);
    root->right = new Node(30);

    root->left->left = new Node(40);
    root->left->right = new Node(50);

    root->right->left = new Node(60);
    root->right->right = new Node(70);

    root->left->left->left = new Node(80);

    int choice;

    do {
        cout << "preorder Traversal\n";
        cout << "inorder Traversal\n";
        cout << "postorder Traversal\n";
        cout << "exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "\nPreorder Traversal: ";
            preorder(root);
            break;

        case 2:
            cout << "\nInorder Traversal: ";
            inorder(root);
            break;

        case 3:
            cout << "\nPostorder Traversal: ";
            postorder(root);
            break;

        case 4:
            cout << "\nProgram terminated.";
            break;

        default:
            cout << "\nInvalid choice! Try again.";
        }

    } while (choice != 4);

    return 0;
}
