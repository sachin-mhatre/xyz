

//cscan
#include<iostream>
using namespace std;

int main()
{
    int n;

    cout<<"Enter number of requests: ";
    cin>>n;

    int req[n];

    cout<<"Enter request sequence:\n";

    for(int i=0;i<n;i++)
        cin>>req[i];

    int head;

    cout<<"Enter initial head position: ";
    cin>>head;

    // Sorting requests
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(req[j] > req[j+1])
            {
                int temp = req[j];
                req[j] = req[j+1];
                req[j+1] = temp;
            }
        }
    }

    int totalSeek = 0;

    cout<<"\nC-SCAN Disk Scheduling\n\n";

    cout<<"Step\tHead Movement\tTracks Traversed\n";

    int step = 1;

    int lastIndex = -1;

    // Move RIGHT first
    for(int i=0;i<n;i++)
    {
        if(req[i] >= head)
        {
            int distance;

            if(req[i] > head)
                distance = req[i] - head;
            else
                distance = head - req[i];

            cout<<step<<"\t";
            cout<<head<<" -> "<<req[i]<<"\t\t";
            cout<<distance<<endl;

            totalSeek += distance;

            head = req[i];

            lastIndex = i;

            step++;
        }
    }

    // Jump to first request
    if(lastIndex != -1 && lastIndex != 0)
    {
        int distance;

        if(head > req[0])
            distance = head - req[0];
        else
            distance = req[0] - head;

        cout<<step<<"\t";
        cout<<head<<" -> "<<req[0]<<"\t\t";
        cout<<distance<<endl;

        totalSeek += distance;

        head = req[0];

        step++;
    }

    // Continue moving RIGHT again
    for(int i=0;i<lastIndex;i++)
    {
        int distance;

        if(req[i] > head)
            distance = req[i] - head;
        else
            distance = head - req[i];

        cout<<step<<"\t";
        cout<<head<<" -> "<<req[i]<<"\t\t";
        cout<<distance<<endl;

        totalSeek += distance;

        head = req[i];

        step++;
    }

    float avgSeek = (float)totalSeek / n;

    cout<<"\nTotal Head Movement: "<<totalSeek<<endl;

    cout<<"Average Seek Time: "<<avgSeek<<endl;

    return 0;
}