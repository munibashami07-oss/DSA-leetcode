
#include <iostream>
using namespace std;

class MinHeap {
private:
    static const int MAX_SIZE = 100;
    int heap[MAX_SIZE];
    int size;

    int parent(int i) {
        return (i - 1) / 2;
    }

    int leftChild(int i) {
        return 2 * i + 1;
    }

    int rightChild(int i) {
        return 2 * i + 2;
    }

    void swapValues(int &a, int &b) {
        int temp = a;
        a = b;
        b = temp;
    }

    // Move element upward
    void heapifyUp(int index) {
        while (index > 0 &&
               heap[index] < heap[parent(index)]) {

            swapValues(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }

    // Move element downward
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);

        if (left < size &&
            heap[left] < heap[smallest]) {
            smallest = left;
        }

        if (right < size &&
            heap[right] < heap[smallest]) {
            smallest = right;
        }

        if (smallest != index) {
            swapValues(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

public:
    MinHeap() {
        size = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == MAX_SIZE;
    }

    // Insert element
    void insert(int value) {
        if (isFull()) {
            cout << "Heap is full!\n";
            return;
        }

        heap[size] = value;
        heapifyUp(size);
        size++;
    }

    // Return minimum element
    int peek() {
        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return -1;
        }

        return heap[0];
    }

    // Remove minimum element
    int extractMin() {
        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return -1;
        }

        int minValue = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0) {
            heapifyDown(0);
        }

        return minValue;
    }

    // Delete element at a specific index
    void deleteAtIndex(int index) {
        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return;
        }

        if (index < 0 || index >= size) {
            cout << "Invalid index!\n";
            return;
        }

        heap[index] = heap[size - 1];
        size--;

        if (index < size) {
            if (index > 0 &&
                heap[index] < heap[parent(index)]) {
                heapifyUp(index);
            }
            else {
                heapifyDown(index);
            }
        }
    }

    // Display heap array
    void display() {
        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return;
        }

        for (int i = 0; i < size; i++) {
            cout << heap[i] << " ";
        }

        cout << endl;
    }
};

int main() {
    MinHeap h;

    h.insert(50);
    h.insert(30);
    h.insert(70);
    h.insert(20);
    h.insert(40);
    h.insert(60);
    h.insert(80);
    h.insert(90);
    h.insert(85);

    cout << "Min Heap: ";
    h.display();

    cout << "Minimum element: " << h.peek() << endl;

    cout << "Extracted minimum: "
         << h.extractMin() << endl;

    cout << "After extractMin: ";
    h.display();

    h.deleteAtIndex(2);

    cout << "After deleting index 2: ";
    h.display();

    return 0;
}
