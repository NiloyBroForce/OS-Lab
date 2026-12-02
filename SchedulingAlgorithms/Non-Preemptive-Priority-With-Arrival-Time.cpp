
#include <iostream>
#include <algorithm>

using namespace std;

struct Process
{
    int p;
    int at;
    int bt;
    int prio;
    int wt;
    int tat;
};

bool compare(Process a, Process b)
{
    return a.prio < b.prio;
}

int main()
{
    int n = 5;
    float awt = 0, atat = 0;
    int ct = 0;

    Process pro[n]{};

    for (int i = 0; i < n; i++)
    {
        cout << "Enter Process, arrival time, burst time and priority:" << endl;
        cin >> pro[i].p >> pro[i].at >> pro[i].bt >> pro[i].prio;
    }

    // array to track completed processes
    bool done[n]{};

    cout << "PR\tBT\tWT\tTAT\n";

for (int i = 0; i < n; i++)
{
    int idx = -1; // No process selected initially

    for (int j = 0; j < n; j++)
    {
        if (!done[j] && pro[j].at <= ct)
        {
            if (idx == -1 || compare(pro[j], pro[idx]))
            {
                idx = j; // Store the index of the selected process
            }
        }
    }

    if (idx == -1)
    {
        int next = -1; // No next arriving process selected yet

        for (int j = 0; j < n; j++)
        {
            if (!done[j])
            {
                if (next == -1 || pro[j].at < pro[next].at)
                {
                    next = j; // Store the next process's index
                }
            }
        }

        ct = pro[next].at; // Move CPU time to the next arrival time

        i--; // Undo the outer loop increment because no process executed

        continue;
    }

    // Calculate waiting time
    pro[idx].wt = ct - pro[idx].at;

    ct = ct + pro[idx].bt;

    // Calculate turnaround time
    pro[idx].tat = pro[idx].wt + pro[idx].bt;

    
    awt += pro[idx].wt;

    atat += pro[idx].tat;

    done[idx] = true;

    cout << pro[idx].p << "\t"
         << pro[idx].bt << "\t"
         << pro[idx].wt << "\t"
         << pro[idx].tat << endl;
}

    awt = awt / n;
    atat = atat / n;

    cout << "\nAverage waiting time: " << awt << endl;
    cout << "\nAverage turnaround time: " << atat << endl;
}

/*
0 0 5 3
1 2 8 2
2 3 3 1
3 4 6 0
4 8 2 4
*/
