
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, choice;
    cout << "Enter array size: ";
    cin >> n;

    vector<int> arr(n), bubble(n), selection(n);

    cout << "Enter array elements: ";
    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << "1. Ascending Order\n";
    cout << "2. Descending Order\n";
    cout << "Enter your choice: ";
    cin >> choice;

    bubble = arr;
    selection = arr;

    int bubbleSwaps = 0;
    int selectionSwaps = 0;

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            bool condition;

            if(choice == 1)
                condition = bubble[j] > bubble[j + 1];
            else
                condition = bubble[j] < bubble[j + 1];

            if(condition)
            {
                int temp = bubble[j];
                bubble[j] = bubble[j + 1];
                bubble[j + 1] = temp;
                bubbleSwaps++;
            }
        }
    }
    for(int i = 0; i < n - 1; i++)
    {
        int index = i;

        for(int j = i + 1; j < n; j++)
        {
            if(choice == 1 && selection[j] < selection[index])
                index = j;

            else if(choice == 2 && selection[j] > selection[index])
                index = j;
        }

        if(index != i)
        {
            int temp = selection[i];
            selection[i] = selection[index];
            selection[index] = temp;
            selectionSwaps++;
        }
    }

    cout << "\nBubble Sort: ";
    for(int i = 0; i < n; i++)
    {
        cout << bubble[i] << " ";
    }

    cout << "\nBubble Sort Swaps: " << bubbleSwaps;

    cout << "\n\nSelection Sort: ";
    for(int i = 0; i < n; i++)
    {
        cout << selection[i] << " ";
    }

    cout << "\nSelection Sort Swaps: " << selectionSwaps;

    cout << "\n\nComparison: ";

    if(bubbleSwaps < selectionSwaps)
        cout << "Bubble Sort performs fewer swaps.";
    else if(selectionSwaps < bubbleSwaps)
        cout << "Selection Sort performs fewer swaps.";
    else
        cout << "Both algorithms perform equal swaps.";

    return 0;
}
