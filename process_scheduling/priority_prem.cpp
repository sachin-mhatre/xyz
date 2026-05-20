
#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Enter total number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50], pr[50], rt[50];
    int ct[50], tat[50], wt[50];
    int seq[500], timeMark[500];

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "\nEnter arrival time for process " << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter burst time for process " << pid[i] << ": ";
        cin >> bt[i];

        cout << "Enter priority for process " << pid[i] << ": ";
        cin >> pr[i];

        rt[i] = bt[i];
    }

    int currTime = 0, completed = 0, k = 0, last = -1;

    while (completed < n)
    {
        int idx = -1;

        for (int i = 0; i < n; i++)
        {
            if (at[i] <= currTime && rt[i] > 0)
            {
                if (idx == -1 || pr[i] < pr[idx])
                    idx = i;
                else if (pr[i] == pr[idx])
                {
                    if (rt[i] < rt[idx])
                        idx = i;
                }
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
                completed++;
            }
        }
    }

    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n";

    float totalTAT = 0, totalWT = 0;

    for (int i = 0; i < n; i++)
    {
        cout << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << pr[i] << "\t"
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