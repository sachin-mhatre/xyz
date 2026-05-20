
//sstf
#include<iostream>
using namespace std;

int main()
{
    int n;
    cout<<"Enter number of Processes: ";
    cin>>n;

    int req[n];
    cout<<"Enter Request Sequence: \n";
    for(int i =0;i<n;i++)
        cin>>req[i];
    
    int head;
    cout<<"Enter initial head position: ";
    cin>>head;

    int visited[n];
    for(int i=0;i<n;i++)
    visited[i]=0;
    int totalSeekTime = 0;

    cout<<"\nSSTF\n";
    cout<<"Step\tCurrent Head\tTracks Traversed\n";

    for(int i =0;i<n;i++)
    {
        int min = 99999;
        int index;

        //find nearest distnce from all requets 
        for(int j=0;j<n;j++)
        {
            if(visited[j]==0)
            {
                int distance;

                if(req[j]>head)
                    distance = req[j]-head;
                else
                    distance = head - req[j];

                if(distance<min)
                {
                    min = distance;
                    index = j;
                }
                
            }
        }

        visited[index]=1;
        cout<<i+1<<"\t";
        cout<<head<<" -> "<<req[index]<< "\t\t";
        cout<<min<<endl;

        totalSeekTime += min;
        head = req[index];
    }

    float avgSeek = (float)totalSeekTime/n;

     cout << "\nTotal Head Movement: " << totalSeekTime << endl;

    cout << "Average Seek Time: " << avgSeek << endl;

    return 0;
}

