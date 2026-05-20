#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter total number of processes: ";
    cin >> n;

    int pid[50], at[50], bt[50];
    int ct[50], tat[50], wt[50];
    bool completed[50] = {false};

    // For Gantt Chart
    int ganttPID[50];
    int ganttTime[51];
    int ganttIndex = 0;

    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;

        cout << "\nEnter arrival time for process " << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter burst time for process " << pid[i] << ": ";
        cin >> bt[i];
    }

    int currTime = 0;
    int completedCount = 0;

    while(completedCount < n) {

        int shortest = -1;
        int minBT = 9999;

        for(int i = 0; i < n; i++) {

            if(at[i] <= currTime && !completed[i]) {

                if(bt[i] < minBT) {
                    minBT = bt[i];
                    shortest = i;
                }

                else if(bt[i] == minBT) {

                    if(at[i] < at[shortest]) {
                        shortest = i;
                    }
                }
            }
        }

        // If no process has arrived
        if(shortest == -1) {
            currTime++;
        }

        else {

            // Store Gantt chart data
            ganttPID[ganttIndex] = pid[shortest];
            ganttTime[ganttIndex] = currTime;

            ct[shortest] = currTime + bt[shortest];
            
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];

            currTime = ct[shortest];

            ganttTime[ganttIndex + 1] = currTime;

            completed[shortest] = true;
            completedCount++;
            ganttIndex++;
        }
    }

    // Display Table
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

    for(int i = 0; i < ganttIndex; i++) {
        cout << "| P" << ganttPID[i] << " ";
    }

    cout << "|\n";

    for(int i = 0; i <= ganttIndex; i++) {
        cout << ganttTime[i] << "\t";
    }

    return 0;
}