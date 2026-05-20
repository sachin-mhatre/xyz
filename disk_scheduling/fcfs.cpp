//fcfs
#include<iostream>
using namespace std;

int main()
{
    int n;
    cout<<"Enter number of processes: ";
    cin>>n;

    int req[n];

    cout<<"Enter disk request sequence: \n";
    
    for(int i=0;i<n;i++)
    {
        cin>>req[i];
    }

    int head;
    cout<<"Enter inital head position: ";
    cin>>head;

    int totalSeekTime=0;

    cout<<"\nFCFS Disk Scheduling\n";
    cout<<"Step\tCurrent Head\tTracks Traversed\n";

    for(int i=0;i<n;i++)
    {
        
        int tracks;

        if(req[i]>head)
            tracks = req[i]- head;
        else
            tracks = head- req[i];

        cout << i + 1 << "\t";
        cout << head << " -> " << req[i] << "\t\t";
        cout << tracks << endl;

        totalSeekTime+=tracks;

        head = req[i];
        }

        float avgSeekTime = (float)totalSeekTime/n;

        cout<<"\nTotal Head Movement "<<totalSeekTime<<endl;

        cout << "Average Seek Time: " << avgSeekTime << endl;

    return 0;
}




