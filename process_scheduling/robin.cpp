
#include <iostream>
using namespace std;

int main()
{
    int n, tq;

    cout << "Enter total number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50], rt[50];
    int ct[50], tat[50], wt[50];

    int q[500], front = 0, rear = 0;
    int seq[500], timeMark[500];

    bool added[50] = {false};

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "\nEnter arrival time for process " << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter burst time for process " << pid[i] << ": ";
        cin >> bt[i];

        rt[i] = bt[i];
    }

    cout << "\nEnter Time Quantum: ";
    cin >> tq;

    int currTime = 0, completed = 0, k = 0;

    while (completed < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (at[i] <= currTime && !added[i])
            {
                q[rear++] = i;
                added[i] = true;
            }
        }

        if (front == rear)
        {
            currTime++;
            continue;
        }

        int i = q[front++];

        seq[k] = pid[i];
        timeMark[k] = currTime;
        k++;

        if (rt[i] > tq)
        {
            rt[i] -= tq;
            currTime += tq;
        }
        else
        {
            currTime += rt[i];
            rt[i] = 0;

            ct[i] = currTime;
            tat[i] = ct[i] - at[i];
            wt[i] = tat[i] - bt[i];

            completed++;
        }

        for (int j = 0; j < n; j++)
        {
            if (at[j] <= currTime && !added[j])
            {
                q[rear++] = j;
                added[j] = true;
            }
        }

        if (rt[i] > 0)
            q[rear++] = i;
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    float totalTAT = 0, totalWT = 0;

    for (int i = 0; i < n; i++)
    {
        cout << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;

        totalTAT += tat[i];
        totalWT += wt[i];
    }

    cout << "\nAverage Turnaround Time = " << totalTAT / n;
    cout << "\nAverage Waiting Time = " << totalWT / n;

    cout << "\n\nGantt Chart:\n|";

    for (int i = 0; i < k; i++)
        cout << " P" << seq[i] << " |";

    cout << "\n" << timeMark[0];

    for (int i = 1; i < k; i++)
        cout << "\t" << timeMark[i];

    cout << "\t" << currTime;

    return 0;
}