
#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <vector>
#include <chrono>

using namespace std;

mutex m;                 // Protects readerCount
shared_mutex wrt;        // Protects shared resource

int readerCount = 0;

void read(int id)
{
    wrt.lock_shared();  // Acquire shared access

    m.lock();
    readerCount++;

    cout << "\nReader is reading"
         << " Active readers: " << readerCount << endl;

    m.unlock();

    this_thread::sleep_for(chrono::seconds(3));

    m.lock();
    readerCount--;

    cout << "\nReader finished reading."
         << " Active readers: " << readerCount << endl;

    m.unlock();

    wrt.unlock_shared();  // Release shared access
}

void write(int id)
{
    wrt.lock();  // Acquire exclusive access

    cout << "\nWriter writing\n";

    this_thread::sleep_for(chrono::seconds(3));

    cout << "\nWriter finished writing.\n";

    wrt.unlock();  // Release exclusive access
}

int main()
{
    vector<thread> threads;

    int choice;
    int readerID = 0;
    int writerID = 0;

    do
    {
        cout << "\n\n SELECT OPERATION";
        cout << "\n1) Start Reader";
        cout << "\n2) Start Writer";
        cout << "\n3) Wait for all operations";
        cout << "\n4) Exit";
        cout << "\nEnter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            readerID++;
            threads.emplace_back(read, readerID);
        }
        else if (choice == 2)
        {
            writerID++;
            threads.emplace_back(write, writerID);
        }
        else if (choice == 3)
        {
            for (auto &t : threads)
            {
                if (t.joinable())
                    t.join();
            }

            threads.clear();

            cout << "\nAll operations completed!\n";
        }
        else if (choice == 4)
        {
            cout << "\nWaiting for remaining operations\n";

            for (auto &t : threads)
            {
                if (t.joinable())
                    t.join();
            }

            cout << "\nExiting\n";
        }
        else
        {
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}

