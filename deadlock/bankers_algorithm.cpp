
#include <iostream>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    int alloc[10][10], maxm[10][10], need[10][10];
    int avail[10];

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Maximum Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> maxm[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> avail[j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = maxm[i][j] - alloc[i][j];

    cout << "\nNeed Matrix:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << " : ";
        for (int j = 0; j < m; j++)
            cout << need[i][j] << " ";
        cout << endl;
    }

    bool finish[10] = {false};
    int safeSeq[10];
    int count = 0, step = 1;

    while (count < n)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (!finish[i])
            {
                bool possible = true;

                for (int j = 0; j < m; j++)
                {
                    if (need[i][j] > avail[j])
                    {
                        possible = false;
                        break;
                    }
                }

                if (possible)
                {
                    cout << "\nStep " << step++ << ": P" << i << " can execute";

                    cout << "\nAvailable Before: ";
                    for (int j = 0; j < m; j++)
                        cout << avail[j] << " ";

                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];

                    cout << "\nAvailable After : ";
                    for (int j = 0; j < m; j++)
                        cout << avail[j] << " ";

                    cout << endl;

                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found)
        {
            cout << "\nSystem is not in safe state";
            return 0;
        }
    }

    cout << "\nSystem is in safe state";
    cout << "\nSafe Sequence: ";

    for (int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";

    return 0;
}