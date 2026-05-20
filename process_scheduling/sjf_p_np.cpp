
#include <iostream>
using namespace std;

int main()
{
    int choice;

    while (true)
    {
        cout << "\n----- SJF Scheduling -----";
        cout << "\n1. SJF Non Preemptive";
        cout << "\n2. SJF Preemptive";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 3)
            break;

        int n;
        cout << "\nEnter total number of processes: ";
        cin >> n;

        int pid[50], at[50], bt[50], rt[50];
        int ct[50], tat[50], wt[50];
        int seq[500], timeMark[500];
        bool completed[50] = {false};

        for (int i = 0; i < n; i++)
        {
            pid[i] = i + 1;

            cout << "\nEnter arrival time for process " << pid[i] << ": ";
            cin >> at[i];

            cout << "Enter burst time for process " << pid[i] << ": ";
            cin >> bt[i];

            rt[i] = bt[i];
        }

        int currTime = 0, completedCount = 0, k = 0;

        if (choice == 1)
        {
            while (completedCount < n)
            {
                int idx = -1, minBT = 9999;

                for (int i = 0; i < n; i++)
                {
                    if (at[i] <= currTime && !completed[i])
                    {
                        if (bt[i] < minBT)
                        {
                            minBT = bt[i];
                            idx = i;
                        }
                    }
                }

                if (idx == -1)
                    currTime++;
                else
                {
                    seq[k] = pid[idx];
                    timeMark[k] = currTime;
                    k++;

                    ct[idx] = currTime + bt[idx];
                    currTime = ct[idx];

                    tat[idx] = ct[idx] - at[idx];
                    wt[idx] = tat[idx] - bt[idx];

                    completed[idx] = true;
                    completedCount++;
                }
            }
        }
        else if (choice == 2)
        {
            int last = -1;

            while (completedCount < n)
            {
                int idx = -1;

                for (int i = 0; i < n; i++)
                {
                    if (at[i] <= currTime && rt[i] > 0)
                    {
                        if (idx == -1 || rt[i] < rt[idx])
                            idx = i;
                    }
                }

                if (idx == -1)
                {
                    currTime++;
                }
                else
                {
                    if (last != idx)
                    {
                        seq[k] = pid[idx];
                        timeMark[k] = currTime;
                        k++;
                        last = idx;
                    }

                    rt[idx]--;
                    currTime++;

                    if (rt[idx] == 0)
                    {
                        ct[idx] = currTime;
                        tat[idx] = ct[idx] - at[idx];
                        wt[idx] = tat[idx] - bt[idx];
                        completedCount++;
                    }
                }
            }
        }
        else
        {
            cout << "\nInvalid Choice\n";
            continue;
        }

        cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

        float totalTAT = 0, totalWT = 0;

        for (int i = 0; i < n; i++)
        {
            cout << pid[i] << "\t" << at[i] << "\t" << bt[i] << "\t"
                 << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;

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

        cout << "\t" << currTime << endl;
    }

    return 0;
}