#include <iostream>
using namespace std;

int main() {

    int n;

    cout << "Enter total number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50], rt[50];
    int ct[50], tat[50], wt[50];

    // For Gantt Chart
    int gantt[500];
    int ganttTime[500];
    int gIndex = 0;

    for(int i = 0; i < n; i++) {

        pid[i] = i + 1;

        cout << "\nEnter arrival time for process " << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter burst time for process " << pid[i] << ": ";
        cin >> bt[i];

        rt[i] = bt[i];
    }

    int currTime = 0;
    int completedCount = 0;

    while(completedCount < n) {

        int shortest = -1;

        for(int i = 0; i < n; i++) {

            if(at[i] <= currTime && rt[i] > 0) {

                if(shortest == -1 || rt[i] < rt[shortest]) {
                    shortest = i;
                }
            }
        }

        // If no process available
        if(shortest == -1) {
            currTime++;
        }

        else {

            // Store process in Gantt Chart
            gantt[gIndex] = pid[shortest];
            ganttTime[gIndex] = currTime;

            rt[shortest]--;
            currTime++;

            gIndex++;

            if(rt[shortest] == 0) {

                ct[shortest] = currTime;
                tat[shortest] = ct[shortest] - at[shortest];
                wt[shortest] = tat[shortest] - bt[shortest];

                completedCount++;
            }
        }
    }

    // Last ending time
    ganttTime[gIndex] = currTime;

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    float totalTAT = 0, totalWT = 0;

    for(int i = 0; i < n; i++) {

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

    // Gantt Chart
    cout << "\n\nGantt Chart:\n";

    for(int i = 0; i < gIndex; i++) {
        cout << "| P" << gantt[i] << " ";
    }

    cout << "|\n";

    for(int i = 0; i <= gIndex; i++) {
        cout << ganttTime[i] << "\t";
    }

    return 0;
}