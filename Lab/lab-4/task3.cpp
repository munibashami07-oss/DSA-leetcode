#include <iostream>
using namespace std;
class Node {
public:
    int data;
    Node* prev;
    Node* next;

    Node(int value) {
        data = value;
        prev = nullptr;
        next = nullptr;}};
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;}
    void insertAtEnd(int value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void deleteFromBeginning() {
        if (head == nullptr)
            return;

        Node* temp = head;

        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }

        delete temp;
    }

    void display() {
        Node* current = head;

        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void displayHead() {
        if (head != nullptr)
            cout << "New Head: " << head->data << endl;
    }
};

int main() {
    DoublyLinkedList list;
    list.insertAtEnd(5);
    list.insertAtEnd(15);
    list.insertAtEnd(25);
    list.insertAtEnd(35);

    list.deleteFromBeginning();

    list.display();
    list.displayHead();

    return 0;
}
