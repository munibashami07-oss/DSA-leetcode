#include <iostream>
#include <iomanip>
using namespace std;
class Node
{
public:
 int data;
 Node* left;
 Node* right;
 Node(int value)
 {
 data = value;
 left = NULL;
 right = NULL;
 }
};
class BST
{
private:
 Node* root;
 Node* insertRec(Node* root, int value);
 bool searchRec(Node* root, int value);
 void inorderRec(Node* root);
 void preorderRec(Node* root);
 void postorderRec(Node* root);
 Node* findMin(Node* root);
 Node* findMax(Node* root);
 int heightRec(Node* root);
 int countNodesRec(Node* root);
 int countLeavesRec(Node* root);
 void destroyTree(Node* root);
 Node* deleteRec(Node* root, int value);
public:
 BST();
 ~BST();
 void insert(int value);
 bool search(int value);
 void inorder();
 void preorder();
 void postorder();
 void minimum();
 void maximum();
 int height();
 int countNodes();
 int countLeaves();
 void remove(int value);
};
BST::BST()
{
 root = NULL;
}
BST::~BST()
{
 destroyTree(root);
}
void BST::destroyTree(Node* root)
{
 if(root == NULL)
 return;
 destroyTree(root->left);
 destroyTree(root->right);
 delete root;
}
Node* BST::insertRec(Node* root, int value)
{
 if(root == NULL)
 {
 return new Node(value);
 }
 if(value < root->data)
 {
 root->left = insertRec(root->left, value);
 }
 else if(value > root->data)
 {
 root->right = insertRec(root->right, value);
 }
 else
 {
 cout << "Duplicate value ignored: " << value << endl;
 }
 return root;
}
void BST::insert(int value)
{
 root = insertRec(root, value);
}
bool BST::searchRec(Node* root, int value)
{
 if(root == NULL)
 return false;
 if(root->data == value)
 return true;
 if(value < root->data)
 return searchRec(root->left, value);
 else
 return searchRec(root->right, value);
}
bool BST::search(int value)
{
 return searchRec(root, value);
}
void BST::inorderRec(Node* root)
{
 if(root == NULL)
 return;
 inorderRec(root->left);
 cout << root->data << " ";
 inorderRec(root->right);
}
void BST::preorderRec(Node* root)
{
 if(root == NULL)
 return;
 cout << root->data << " ";
 preorderRec(root->left);
 preorderRec(root->right);
}
void BST::postorderRec(Node* root)
{
 if(root == NULL)
 return;
 postorderRec(root->left);
 postorderRec(root->right);
 cout << root->data << " ";
}
void BST::inorder()
{
 inorderRec(root);
 cout << endl;
}
void BST::preorder()
{
 preorderRec(root);
 cout << endl;
}
void BST::postorder()
{
 postorderRec(root);
 cout << endl;
}
Node* BST::findMin(Node* root)
{
 if(root == NULL)
 return NULL;
 while(root->left != NULL)
 {
 root = root->left;
 }
 return root;
 }
Node* BST::findMax(Node* root)
{
 if(root == NULL)
 return NULL;
 while(root->right != NULL)
 {
 root = root->right;
 }
 return root;
}
void BST::minimum()
{
 Node* minNode = findMin(root);
 if(minNode == NULL)
 cout << "Tree is empty" << endl;
 else
 cout << "Minimum value: " << minNode->data << endl;
}
void BST::maximum()
{
 Node* maxNode = findMax(root);
 if(maxNode == NULL)
 cout << "Tree is empty" << endl;
 else
 cout << "Maximum value: " << maxNode->data << endl;
}
int BST::heightRec(Node* root)
{
 if(root == NULL)
 return -1; // height in terms of edges
 int leftHeight = heightRec(root->left);
 int rightHeight = heightRec(root->right);
 if(leftHeight > rightHeight)
 return leftHeight + 1;
 else
 return rightHeight + 1;
}
int BST::countNodesRec(Node* root)
{
 if(root == NULL)
 return 0;
 return 1 + countNodesRec(root->left) + countNodesRec(root->right);
}
int BST::countLeavesRec(Node* root)
{
 if(root == NULL)
 return 0;
 if(root->left == NULL && root->right == NULL)
 return 1;
 return countLeavesRec(root->left) + countLeavesRec(root->right);
}
int BST::height()
{
 return heightRec(root);
}
int BST::countNodes()
{
 return countNodesRec(root);
}
int BST::countLeaves()
{
 return countLeavesRec(root);
}
Node* BST::deleteRec(Node* root, int value)
{
 if(root == NULL)
 return NULL;
 if(value < root->data)
 root->left = deleteRec(root->left, value);
 else if(value > root->data)
 root->right = deleteRec(root->right, value);
 else
 {
 // Case 1 (no child) and Case 2 (only right child)
 if(root->left == NULL)
 {
 Node* child = root->right;
 delete root;
 return child;
 }
 // Case 2 (only left child)
 if(root->right == NULL)
 {
 Node* child = root->left;
 delete root;
 return child;
 }
 // Case 3: two children, use inorder successor
 Node* succ = findMin(root->right);
 root->data = succ->data;
 root->right = deleteRec(root->right, succ->data);
 }
 return root;
}
void BST::remove(int value)
{
 Node* current = root;
 while(current != NULL && current->data != value)
 current = (value < current->data) ? current->left : current->right;
 if(current == NULL)
 {
 cout << value << " not found in BST" << endl;
 return;
 }
 if(current->left == NULL && current->right == NULL)
 cout << "Case: node with no child" << endl;
 else if(current->left == NULL || current->right == NULL)
 cout << "Case: node with one child" << endl;
 else
 cout << "Case: node with two children, inorder successor = "
      << findMin(current->right)->data << endl;
 root = deleteRec(root, value);
 cout << value << " deleted" << endl;
}
int main()
{
 BST tree;
 int values[] = {50, 30, 70, 20, 40, 60, 80};
 for(int i = 0; i < 7; i++)
 tree.insert(values[i]);
 int choice, key;
 do
 {
 cout << "\n1. Insert\n2. Search\n3. Inorder\n4. Preorder\n5. Postorder\n"
      << "6. Minimum\n7. Maximum\n8. Height\n9. Count nodes\n10. Count leaves\n"
      << "11. Delete\n0. Exit\nEnter choice: ";
 if(!(cin >> choice))
 break;
 if(choice == 1 || choice == 2 || choice == 11)
 {
 cout << "Enter value: ";
 if(!(cin >> key))
 break;
 }
 switch(choice)
 {
 case 1: tree.insert(key); break;
 case 2: cout << key << (tree.search(key) ? " found" : " not found") << " in BST" << endl; break;
 case 3: tree.inorder(); break;
 case 4: tree.preorder(); break;
 case 5: tree.postorder(); break;
 case 6: tree.minimum(); break;
 case 7: tree.maximum(); break;
 case 8: cout << "Height of tree: " << tree.height() << endl; break;
 case 9: cout << "Total nodes: " << tree.countNodes() << endl; break;
 case 10: cout << "Leaf nodes: " << tree.countLeaves() << endl; break;
 case 11: tree.remove(key); break;
 case 0: cout << "Exiting" << endl; break;
 default: cout << "Invalid choice" << endl;
 }
 } while(choice != 0);
 return 0;
}