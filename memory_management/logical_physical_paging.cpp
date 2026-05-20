
#include <iostream>
using namespace std;

int main()
{
    int pageSize, pages;

    cout << "Enter page size: ";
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
        cout << "\nInvalid Logical Address";
        return 0;
    }

    int frameNo = pageTable[pageNo];
    int physicalAddress = frameNo * pageSize + offset;

    cout << "\nPage Number = " << pageNo;
    cout << "\nOffset = " << offset;
    cout << "\nFrame Number = " << frameNo;
    cout << "\nPhysical Address = " << physicalAddress;

    return 0;
}

//logical to physical using segmentation

#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of segments: ";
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
        cout << "\nInvalid Logical Address";
        return 0;
    }

    int physicalAddress = base[segNo] + offset;

    cout << "\nSegment Number = " << segNo;
    cout << "\nOffset = " << offset;
    cout << "\nBase Address = " << base[segNo];
    cout << "\nPhysical Address = " << physicalAddress;

    return 0;
}
