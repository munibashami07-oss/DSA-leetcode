// Create a menu-driven C++ program that builds a binary tree and must implement deletion from 
// a BST using the inorder successor method. Your function should correctly handle all three cas
//deleting a leaf node, deleting a node with one child, and deleting a node with two children.
// LAB TASK: Complete this function yourself.
// Use inorder successor method.
Node* BST::deleteRec(Node* root, int value)
{
 // Step 1: If tree/subtree is empty, return NULL.
 if (root == NULL) return NULL;
 
 // Step 2: If value is smaller than root->data, delete from left subtree.
 if (value < root->data){
   root->left = deleteRec(root->left , root->data)
    Node *temp ; 
    temp = root->left; 
    delete temp; 
 }
 // Step 3: If value is greater than root->data, delete from right subtree.
  if (value > root->data){
   root->right = deleteRec(root->right , root->data)
    Node *temp ; 
    temp = root->right; 
    delete temp; 
 }
 // Step 4: Otherwise, current node is the node to delete.

else{
//CASE1
if (root->left == NULL) {
            Node* child = root->right;  
            delete root;
            return child;
   }   }
 // Handle the following cases:
 // Case 1: no child
 // Case 2: one child
 // Case 3: two children
 // find inorder successor from right subtree,
 // copy successor data into current node,
 // delete successor from right subtree.
 return root;
}
void BST::remove(int value)
{
 root = deleteRec(root, value);
}