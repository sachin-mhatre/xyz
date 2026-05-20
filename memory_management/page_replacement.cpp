
#include <iostream>
using namespace std;

int main()
{
    int choice;

    while (true)
    {
        cout << "\n----- PAGE REPLACEMENT -----";
        cout << "\n1. FIFO";
        cout << "\n2. LRU";
        cout << "\n3. Optimal";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 4)
            break;

        int n, f;

        cout << "\nEnter number of pages: ";
        cin >> n;

        int page[100];

        cout << "Enter page reference string:\n";
        for (int i = 0; i < n; i++)
            cin >> page[i];

        cout << "Enter number of frames: ";
        cin >> f;

        int frame[20], time[20];

        for (int i = 0; i < f; i++)
        {
            frame[i] = -1;
            time[i] = 0;
        }

        int faults = 0, ptr = 0, cnt = 0;

        cout << "\nPage\tFrames\n";

        for (int i = 0; i < n; i++)
        {
            int hit = 0;

            for (int j = 0; j < f; j++)
            {
                if (frame[j] == page[i])
                {
                    hit = 1;

                    if (choice == 2)
                        time[j] = ++cnt;
                }
            }

            if (!hit)
            {
                faults++;

                if (choice == 1)    
                {
                    frame[ptr] = page[i];
                    ptr = (ptr + 1) % f;
                }

                else if (choice == 2)   
                {
                    int idx = 0;

                    for (int j = 1; j < f; j++)
                    {
                        if (time[j] < time[idx])
                            idx = j;
                    }

                    for (int j = 0; j < f; j++)
                    {
                        if (frame[j] == -1)
                        {
                            idx = j;
                            break;
                        }
                    }

                    frame[idx] = page[i];
                    time[idx] = ++cnt;
                }

                else if (choice == 3)   
                {
                    int idx = -1, farthest = -1;

                    for (int j = 0; j < f; j++)
                    {
                        if (frame[j] == -1)
                        {
                            idx = j;
                            break;
                        }

                        int k, found = 0;

                        for (k = i + 1; k < n; k++)
                        {
                            if (frame[j] == page[k])
                            {
                                found = 1;
                                if (k > farthest)
                                {
                                    farthest = k;
                                    idx = j;
                                }
                                break;
                            }
                        }

                        if (!found)
                        {
                            idx = j;
                            break ;
                        }
                    }

                    frame[idx] = page[i];
                }
            }

            cout << page[i] << "\t";

            for (int j = 0; j < f; j++)
            {
                if (frame[j] != -1)
                    cout << frame[j] << " ";
                else
                    cout << "- ";
            }

            if (hit)
                cout << "Hit";
            else
                cout << "Fault";

            cout << endl;
        }

        cout << "\nTotal Page Faults = " << faults << endl;
    }

    return 0;
}
