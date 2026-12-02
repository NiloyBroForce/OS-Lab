
#include <iostream>
using namespace std;

int n = 5;
int mutex = 1; // 1 = unlocked
int full = 0;  // Number of occupied slots
int empty = n; // Number of available slots
int items = 0;

int wait(int &s)
{
    if (s <= 0)
        return 0;

    s--;
    return 1;
}

void signal(int &s)
{
    s++;
}

void producer()
{
    // Check if an empty slot is available
    if (!wait(empty))
    {
        cout << "\nThe buffer is full!\n";
        return;
    }

    // Acquire mutex
    if (!wait(mutex))
    {
        signal(empty);
        cout << "\nBuffer is currently locked!\n";
        return;
    }

    // Produce an item
    items++;
    cout << "\nProducer produced item-" << items;

    // Release mutex and increase full count
    signal(mutex);
    signal(full);
}

void consumer()
{
    // Check if an item is available
    if (!wait(full))
    {
        cout << "\nThe buffer is empty!\n";
        return;
    }

    // Acquire mutex
    if (!wait(mutex))
    {
        signal(full);
        cout << "\nBuffer is currently locked!\n";
        return;
    }

    // Consume an item
    cout << "\nConsumer consumed item-" << items;
    items--;

    // Release mutex and increase empty count
    signal(mutex);
    signal(empty);
}

int main()
{
    cout << "Enter the buffer size: ";
    cin >> n;

    empty = n;

    int choice;

    do
    {
        cout << "\n\n SELECT OPERATION\n";
        cout << "\n1) Produce an item";
        cout << "\n2) Consume an item";
        cout << "\n3) Check if full";
        cout << "\n4) Check if empty";
        cout << "\n5) Exit\n";
        cout << "\nEnter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            producer();
        }
        else if (choice == 2)
        {
            consumer();
        }
        else if (choice == 3)
        {
            if (full == n)
                cout << "\nThe buffer is full!\n";
            else
                cout << "\nThe buffer has more space\n";
        }
        else if (choice == 4)
        {
            if (empty == n)
                cout << "\nThe buffer is empty!\n";
            else
                cout << "\nThe buffer has more items\n";
        }
        else if (choice == 5)
        {
            cout << "\nExiting code\n\n";
        }
        else
        {
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}

