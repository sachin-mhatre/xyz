#include <iostream>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    int alloc[10][10], req[10][10];
    int avail[10];

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Request Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> req[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> avail[j];

    bool finish[10];
    for (int i = 0; i < n; i++)
    {
        bool zero = true;
        for (int j = 0; j < m; j++)
        {
            if (alloc[i][j] != 0)
            {
                zero = false;
                break;
            }
        }

        if (zero)
            finish[i] = true;
        else
            finish[i] = false;
    }

    int seq[10], k = 0, step = 1;

    while (true)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (!finish[i])
            {
                bool possible = true;

                for (int j = 0; j < m; j++)
                {
                    if (req[i][j] > avail[j])
                    {
                        possible = false;
                        break;
                    }
                }

                if (possible)
                {
                    cout << "\nStep " << step++ << ": P" << i << " can finish";

                    cout << "\nAvailable Before: ";
                    for (int j = 0; j < m; j++)
                        cout << avail[j] << " ";

                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];

                    cout << "\nAvailable After : ";
                    for (int j = 0; j < m; j++)
                        cout << avail[j] << " ";

                    cout << endl;

                    finish[i] = true;
                    seq[k++] = i;
                    found = true;
                }
            }
        }

        if (!found)
            break;
    }

    bool deadlock = false;

    for (int i = 0; i < n; i++)
    {
        if (!finish[i])
        {
            deadlock = true;
            break;
        }
    }

    if (!deadlock)
    {
        cout << "\nNo Deadlock Detected";
        cout << "\nExecution Sequence: ";

        for (int i = 0; i < k; i++)
            cout << "P" << seq[i] << " ";
    }
    else
    {
        cout << "\nDeadlock Detected";
        cout << "\nProcesses in Deadlock: ";

        for (int i = 0; i < n; i++)
        {
            if (!finish[i])
                cout << "P" << i << " ";
        }
    }

    return 0;
}