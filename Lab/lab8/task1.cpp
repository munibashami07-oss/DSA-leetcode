//task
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
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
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
    preorder(root->right);}
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    visit(root);
    inorder(root->right);}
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
        cout << "\n1. Recursive Preorder Traversal\n";
cout << "2. Recursive Inorder Traversal\n";
 cout << "3. Recursive Postorder Traversal\n";
cout << "4. Exit\n";

        cout << "Enter chice: ";
        cin >> choice;

        if (cin.fail()) {
    cout << RED << "wrong entry"
         << RESET << endl;
    cin.clear();
    cin.ignore(1000, '\n');
   continue;
}
     switch (choice) {
case 1:cout <<YELLOW<< "\npreorder traversal: ";
    preorder(root);
    cout<<RESET;
            break;
    case 2:
            cout <<RED<< "\ninorder traversal: ";
            inorder(root);
                cout<<RESET;
            break;

          case 3:
              cout <<GREEN<< "\npostorder traversal: ";
            postorder(root);
                cout<<RESET;
            break;   case 4:
  cout << "\nexit";
            break;

        default:
            cout <<RESET<< "\nInvalid";
        }

    } while (choice != 4);

    return 0;
}
