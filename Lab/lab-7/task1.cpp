#include <iostream>
using namespace std;
int main()
{
    int arr[10] = {45, 12, 78, 23, 56, 9, 34, 89, 5, 67};
cout << "Original Array: ";
    for(int i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }
    for(int i = 0; i < 9; i++)
    { int minIndex = i;
        for(int j = i + 1; j < 10; j++)
        {
            if(arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }
        if(minIndex != i)
        {   int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;}}
cout << "\nSorted Array: ";
    for(int i = 0; i < 10; i++)
    {
        cout << arr[i] << " ";
    }}
