// 1. Create a binary tree dynamically using pointers
// 2. Implement BFS traversal using a queue
// 3. Display nodes level by level from left to right
// 4. Count total number of nodes and display total count
#include <iostream>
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
class Queue {
private:
    Node* arr[100];
    int front;
    int rear;

public:
    Queue() {
        front = 0;
        rear = 0;
    }

    bool isEmpty() {
        return front == rear;
    }

    void enqueue(Node* node) {
        if (rear < 100) {
            arr[rear] = node;
            rear++;
        }
    }

    Node* dequeue() {
        if (isEmpty())
            return NULL;

        Node* temp = arr[front];
        front++;

        return temp;
    }

    int size() {
        return rear - front;
    }
};

void BFS(Node* root) {

    if (root == NULL)
        return;

    Queue q;

    q.enqueue(root);

    int count = 0;
    int level = 1;

    while (!q.isEmpty()) {
              int size = q.size();
        cout << "Level " << level << ": ";
        for (int i = 0; i < size; i++) {
            Node* curr = q.dequeue();
            cout << curr->data << " ";
            count++;
            if (curr->left != NULL) {
                q.enqueue(curr->left);
            }
            if (curr->right != NULL) {
                q.enqueue(curr->right);
            }        }

        cout << endl;
        level++;
    }

    cout << "\nT.number of nodes: " << count;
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
