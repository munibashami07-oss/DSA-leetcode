#include <iostream>
using namespace std;
class Node {
public:
    int data;
    Node* next;
};
int main() {
    Node* head = NULL;
    Node* current = NULL;
    for (int i = 1; i <= 5; i++) {
        Node* newNode = new Node();
        cout << "Enter value: ";
        cin >> newNode->data;
        newNode->next = NULL;
        if (head == NULL) {
            head = newNode;
            current = newNode;
        } else {
            current->next = newNode;
            current = newNode;}}
    current->next = head;
    int key;
    cout << "Enter element to search: ";
    cin >> key;
    bool found = false;
    current = head;

    if (head != NULL) {
        do {
            if (current->data == key) {
                found = true;
                break;
            }

            current = current->next;

        } while (current != head);
    }

    if (found)
        cout << "Element Found" << endl;
    else
        cout << "Element Not Found" << endl;

    return 0;
}
