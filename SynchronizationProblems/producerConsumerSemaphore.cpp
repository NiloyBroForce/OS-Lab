
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <queue>
#include <chrono>

using namespace std;

const int BUFFER_SIZE = 5;

queue<int> buffer;

mutex m;

counting_semaphore<BUFFER_SIZE> emptySlots(BUFFER_SIZE);
counting_semaphore<BUFFER_SIZE> full(0);

void producer()
{
    for (int i = 1; i <= 10; i++)
    {
        emptySlots.acquire();     

        m.lock();              // Lock the buffer

        buffer.push(i);        // Add an item
        cout << "Produced: " << i << endl;

        m.unlock();            // Unlock the buffer

        full.release();        // Signal that an item is available

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void consumer()
{
    for (int i = 1; i <= 10; i++)
    {
        full.acquire();        // Wait for an available item

        m.lock();              // Lock the buffer

        int item = buffer.front();
        buffer.pop();          // Remove an item

        cout << "Consumed: " << item << endl;

        m.unlock();            // Unlock the buffer

        emptySlots.release();       // Signal that a slot is available

        this_thread::sleep_for(chrono::milliseconds(800));
    }
}

int main()
{
    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    return 0;
}

