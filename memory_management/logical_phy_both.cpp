
//logical to physical (paging + segmentation)

#include <iostream>
using namespace std;

int main()
{
    int choice;

    while (true)
    {
        cout << "\n----- ADDRESS TRANSLATION -----";
        cout << "\n1. Paging";
        cout << "\n2. Segmentation";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 3)
            break;

        if (choice == 1)
        {
            int pageSize, pages;

            cout << "\nEnter page size: ";
            cin >> pageSize;

            cout << "Enter number of pages: ";
            cin >> pages;

            int pageTable[50];

            cout << "\nEnter frame number for each page:\n";

            for (int i = 0; i < pages; i++)
            {
                cout << "Page " << i << " -> ";
                cin >> pageTable[i];
            }

            int logicalAddress;

            cout << "\nEnter logical address: ";
            cin >> logicalAddress;

            int pageNo = logicalAddress / pageSize;
            int offset = logicalAddress % pageSize;

            if (pageNo >= pages)
            {
                cout << "\nInvalid Logical Address\n";
                continue;
            }

            int frameNo = pageTable[pageNo];
            int physicalAddress = frameNo * pageSize + offset;

            cout << "\nPage Number = " << pageNo;
            cout << "\nOffset = " << offset;
            cout << "\nFrame Number = " << frameNo;
            cout << "\nPhysical Address = " << physicalAddress << endl;
        }

        else if (choice == 2)
        {
            int n;

            cout << "\nEnter number of segments: ";
            cin >> n;

            int base[50], limit[50];

            cout << "\nEnter base address and limit of each segment:\n";

            for (int i = 0; i < n; i++)
            {
                cout << "Segment " << i << " Base: ";
                cin >> base[i];

                cout << "Segment " << i << " Limit: ";
                cin >> limit[i];
            }

            int segNo, offset;

            cout << "\nEnter segment number: ";
            cin >> segNo;

            cout << "Enter offset: ";
            cin >> offset;

            if (segNo >= n || offset >= limit[segNo])
            {
                cout << "\nInvalid Logical Address\n";
                continue;
            }

            int physicalAddress = base[segNo] + offset;

            cout << "\nSegment Number = " << segNo;
            cout << "\nOffset = " << offset;
            cout << "\nBase Address = " << base[segNo];
            cout << "\nPhysical Address = " << physicalAddress << endl;
        }

        else
        {
            cout << "\nInvalid Choice\n";
        }
    }

    return 0;
}