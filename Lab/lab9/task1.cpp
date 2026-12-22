#include <iostream>
using namespace std;

class HashTable
{
private:
    int table[8];
    int SIZE;

public:
    HashTable()
    {
        SIZE = 8;

        for (int i = 0; i < SIZE; i++)
        {
            table[i] = -1;
        }
    }

    int hashFunction(int key)
    {
        return key % SIZE;
    }

    void insert(int key)
    {
        int index = hashFunction(key);
        int originalIndex = index;

        while (table[index] != -1)
        {
            cout << "Collision at index " << index
                 << " for key " << key << endl;

            index = (index + 1) % SIZE;

            if (index == originalIndex)
            {
                cout << "Hash Table is Full!" << endl;
                return;
            }
        }

        table[index] = key;

        cout << "Inserted " << key
             << " at index " << index << endl;
    }

    void display()
    {
        cout << "\nFinal Hash Table:\n";

        cout << "Index\tValue" << endl;

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "\t";

            if (table[i] == -1)
                cout << "Empty";
            else
                cout << table[i];

            cout << endl;
        }
    }

    float loadFactor()
    {
        int count = 0;

        for (int i = 0; i < SIZE; i++)
        {
            if (table[i] != -1)
                count++;
        }

        return (float)count / SIZE;
    }
};

int main()
{
    HashTable ht;

    int keys[] = {18, 26, 35, 42, 50, 17};

    for (int i = 0; i < 6; i++)
    {
        ht.insert(keys[i]);
    }

    ht.display();

    cout << "\nLoad Factor: "
         << ht.loadFactor() << endl;

    return 0;
}
