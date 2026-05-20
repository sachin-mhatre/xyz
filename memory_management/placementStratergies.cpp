#include <iostream>
using namespace std;

int main()
{
    int choice;

    while (true)
    {
        cout << "\n----- MEMORY PLACEMENT STRATEGIES -----";
        cout << "\n1. First Fit";
        cout << "\n2. Best Fit";
        cout << "\n3. Next Fit";
        cout << "\n4. Worst Fit";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 5)
            break;

        int nb, np;

        cout << "\nEnter number of memory blocks: ";
        cin >> nb;

        int block[50], temp[50];

        cout << "Enter block sizes:\n";
        for (int i = 0; i < nb; i++)
        {
            cin >> block[i];
            temp[i] = block[i];
        }
     
        cout << "\nEnter number of processes: ";
        cin >> np;

        int process[50], alloc[50];

        cout << "Enter process sizes:\n";
        for (int i = 0; i < np; i++)
            cin >> process[i];

        for (int i = 0; i < np; i++)
            alloc[i] = -1;

        int last = 0;

        for (int i = 0; i < np; i++)
        {
            int idx = -1;

            if (choice == 1)       
            {
                for (int j = 0; j < nb; j++)
                {
                    if (temp[j] >= process[i])
                    {
                        idx = j;
                        break;
                    }
                }
            }

            else if (choice == 2)   
            {
                int minSpace = 99999;

                for (int j = 0; j < nb; j++)
                {
                    if (temp[j] >= process[i] && temp[j] - process[i] < minSpace)
                    {
                        minSpace = temp[j] - process[i];
                        idx = j;
                    }
                }
            }

            else if (choice == 3)   
            {
                int count = 0, j = last;

                while (count < nb)
                {
                    if (temp[j] >= process[i])
                    {
                        idx = j;
                        last = j;
                        break;
                    }

                    j = (j + 1) % nb;
                    count++;
                }
            }

            else if (choice == 4)  
            {
                int maxSpace = -1;

                for (int j = 0; j < nb; j++)
                {
                    if (temp[j] >= process[i] && temp[j] - process[i] > maxSpace)
                    {
                        maxSpace = temp[j] - process[i];
                        idx = j;
                    }
                }
            }

            if (idx != -1)
            {
                alloc[i] = idx;
                temp[idx] -= process[i];
            }
        }

        cout << "\nProcess\tSize\tBlock No.\n";

        for (int i = 0; i < np; i++)
        {
            cout << "P" << i + 1 << "\t" << process[i] << "\t";

            if (alloc[i] != -1)
                cout << alloc[i] + 1;
            else
                cout << "Not Allocated";

            cout << endl;
        }

        cout << "\nRemaining Block Sizes:\n";
        for (int i = 0; i < nb; i++)
            cout << "Block " << i + 1 << " = " << temp[i] << endl;
    }

    return 0;
}