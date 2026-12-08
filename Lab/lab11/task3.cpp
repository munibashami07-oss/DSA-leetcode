// Create a menu-driven C++ program that builds a binary tree and must implement deletion from 
// a BST using the inorder successor method. Your function should correctly handle all three cas
//deleting a leaf node, deleting a node with one child, and deleting a node with two children.
// LAB TASK: Complete this function yourself.
// Use inorder successor method.
// Students should now combine the previous code blocks into one C++ file. The following main function 
// creates a BST and tests the implemented operations. Run the program and record your own output in the 
// observation section.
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
{public:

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
 void remove(int value);
  BST();
 ~BST();
 Node * deleteRec(Node* root, int value) ; 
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
 // Step 1: If tree/subtree is empty, return NULL.
 if (root == NULL) return NULL;
 
 // Step 2: If value is smaller than root->data, delete from left subtree.
 if (value < root->data){
   root->left = deleteRec(root->left , root->data);
 }
 // Step 3: If value is greater than root->data, delete from right subtree.
  else if (value > root->data){
   root->right = deleteRec(root->right , root->data);
 }
 // Step 4: Otherwise, current node is the node to delete.

else{
//  CASE 1
if (root->left == NULL && root->right ==NULL) {
            Node* temp = root;  
            delete root;
            return NULL;} 
//CASE2 , no left 
if (root->left == NULL) {
            Node* temp = root->right;  
            delete root;
            return temp;} 
   
 //CASE 2 no right
if (root->right == NULL) {
            Node* temp = root->left;  
            delete root;
            return temp;} 

            //case 3 2 children 
 Node* temp = findMin(root->right);
 root->data = temp->data;
 root->right = deleteRec(root->right, temp->data);

}
 return root;
}
 // find inorder successor from right subtree,
 // copy successor data into current node,
 // delete successor from right subtree.
void BST::remove(int value)
{
 Node* current = root;
 while(current != NULL && current->data != value)
 current = (value < current->data) ? current->left : current->right;
 if(current == NULL)
 {
 cout << value << " invalid" << endl;
 return;
 }
 if(current->left == NULL && current->right == NULL)
 cout << "case 1: node with no child" << endl;
 else if(current->left == NULL || current->right == NULL)
 cout << "case 2 : node with one child" << endl;
 else
 cout << "case 3 : node with two children, inorder successor = "
      << findMin(current->right)->data << endl;
 root = deleteRec(root, value);
 cout << value << " deleted" << endl;
}
int main()
{
 BST tree;
 tree.insert(50);
 tree.insert(30);
 tree.insert(70);
 tree.insert(20);
 tree.insert(10);
 tree.insert(40);
 tree.insert(60);
  tree.insert(65);
 tree.insert(80);
int choice, key;
 do
 {
 cout << "\n1. insert \n2. search \n3. inorder\n4. preorder\n5. postorder\n6. minimum\n7. maximum\n8. height\n9. count nodes\n10. count leaves\n 11.delete\n0. exit\nenter choice: ";
 if(!(cin >> choice))
 break;
 if(choice == 1 || choice == 2 )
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
 case 8: cout << "height of tree: " << tree.height() << endl; break;
 case 9: cout << "total nodes: " << tree.countNodes() << endl; break;
 case 10: cout << "leaf nodes: " << tree.countLeaves() << endl; break;
 case 11:
{int ch;
cout << "1. leaf (no child)\n2. one child (left)\n3. one child (right)\n4. two children\nenter choice: ";
    if(!(cin >> ch))
        break;
    if(ch< 1 || ch> 4)
    {cout << "Invalid choice" << endl;break;  }cout << "enter value: ";
 if(!(cin >> key))
        break;
     Node* p = tree.root;
  while(p != NULL && p->data != key)
          p = (key < p->data) ? p->left : p->right;

  if(p == NULL)    {
        cout << key << " not found" << endl;
        break;}
int a;
    if(p->left == NULL && p->right == NULL) a = 1;
    else if(p->right == NULL) a = 2;
    else if(p->left == NULL)a = 3;
    else a = 4;

    if(ch == a) tree.remove(key);
    else
    {
        const char* names[] = {"a leaf", "a node with only a left child",
                               "a node with only a right child", "a node with two children"};
        cout << "can't delete! " << key << " is not " << names[ch - 1]
             << ", it is " << names[a - 1] << endl;
    }
    break;
}
 case 0: cout << "exiting" << endl; break;
 default: cout << "invalid choice" << endl;
 }
 } while(choice != 0);
 return 0;
}
