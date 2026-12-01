// 1. Create a binary tree dynamically using pointers
// 2. Implement BFS traversal using a queue
// 3. Display nodes level by level from left to right
// 4. Count total number of nodes and display total count

#include <iostream>
#include <queue>
using namespace std;

class Node {
public:
    char data;
    Node* left;
    Node* right;

    Node(char value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};
void BFS(Node* root) {

    if (root == NULL)
        return;

    queue<Node*> q;

    q.push(root);

    int count = 0;
    int level = 1;

    while (!q.empty()) {

        int levelSize = q.size();

        cout << "Level " << level << ": ";

        for (int i = 0; i < levelSize; i++) {

            Node* curr = q.front();
            q.pop();

            cout << curr->data << " ";

            count++;

            if (curr->left != NULL) {
                q.push(curr->left);
            }

            // Insert right child
            if (curr->right != NULL) {
                q.push(curr->right);
            }
        }

        cout << endl;
        level++;
    }

    cout << "T.number of nodes: " << count;
}

int main() {

    Node* root = new Node('A');

    root->left = new Node('B');
    root->right = new Node('E');

    root->left->left = new Node('C');
    root->left->right = new Node('D');

    root->right->left = new Node('F');
    BFS(root);

    return 0;
}
