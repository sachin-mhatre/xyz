
#include <iostream>

using namespace std;

int main()
{
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n], ct[n], tat[n], wt[n], rt[n];

    for (int i = 0; i < n; i++)
    {
        cout << "Enter Arrival Time of P" << i + 1 << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> bt[i];
    }

    ct[0] = at[0] + bt[0];

    for (int i = 1; i < n; i++)
    {
        if (ct[i - 1] < at[i])
            ct[i] = at[i] + bt[i];
        else
            ct[i] = ct[i - 1] + bt[i];
    }

    float avgWT = 0, avgTAT = 0;

    cout << "\n-------------------------------------------------------------\n";
    cout << "P_No\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        rt[i] = wt[i];

        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\t"
             << rt[i] << endl;

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    cout << "-------------------------------------------------------------\n";

    cout << "\nAverage Waiting Time = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    cout << "\nGantt Chart:\n";
    cout << "|";

    for (int i = 0; i < n; i++)
        cout << " P" << i + 1 << " |";

    cout << "\n" << at[0];

    for (int i = 0; i < n; i++)
        cout << "\t" << ct[i];

    cout << endl;

    return 0;
}
