#include <iostream>
using namespace std;
int main()
{    int arr[10] = {45, 12, 78, 23, 56, 9, 34, 89, 5, 67};
    cout << "array: ";
    for(int i = 0; i < 10; i++)
    { cout << arr[i] << " ";}
    for(int i = 0; i < 9; i++)
    {for(int j = 0; j < 9 - i; j++)
        {if(arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;}}    }
cout << "\nSorted Array: ";
    for(int i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }}
