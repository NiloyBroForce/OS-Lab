
#include <iostream>
using namespace std;

int writing = 0;       // 1 if a writer is writing
int reading = 0;       // 1 if at least one reader is reading
int readerCount = 0;   // Number of active readers
int mutex = 1;         // Controls access to readerCount
int wrt = 1;           // Controls access to shared data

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

void read()
{
    wait(mutex);  // Lock readerCount

    if (readerCount == 0)
    {
        if (!wait(wrt))
        {
            signal(mutex);
            cout << "\nCannot read, a writer is writing!\n";
            return;
        }

        reading = 1;
    }

    readerCount++;

    cout << "\nReader(" << readerCount << ") is reading\n";

    signal(mutex);  // Unlock readerCount
}

void removeReader()
{
    wait(mutex);  // Lock readerCount

    if (readerCount == 0)
    {
        cout << "\nNo readers are reading!\n";
        signal(mutex);
        return;
    }

    cout << "\nReader(" << readerCount << ") has finished reading.\n";

    readerCount--;

    if (readerCount == 0)
    {
        reading = 0;
        signal(wrt);  // Last reader releases resource
    }

    signal(mutex);  // Unlock readerCount
}

void write()
{
    if (!wait(wrt))
    {
        cout << "\nCannot write, readers or another writer are active!\n";
        return;
    }

    writing = 1;

    cout << "\nWriter is writing\n";
}

void removeWriter()
{
    if (writing == 0)
    {
        cout << "\nCurrently nobody is writing!\n";
        return;
    }

    cout << "\nWriter has finished writing!\n";

    writing = 0;

    signal(wrt);
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n SELECT OPERATION";
        cout << "\n1) Read";
        cout << "\n2) Write";
        cout << "\n3) Delete last reader";
        cout << "\n4) Delete writer";
        cout << "\n5) Exit";
        cout << "\nEnter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            read();
        }
        else if (choice == 2)
        {
            write();
        }
        else if (choice == 3)
        {
            removeReader();
        }
        else if (choice == 4)
        {
            removeWriter();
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

