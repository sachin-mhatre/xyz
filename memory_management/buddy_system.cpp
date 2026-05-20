#include <iostream>
#include <stdlib.h>
using namespace std;

int tree[2050], i, j, k;

void segmentalloc(int, int);
void makedivided(int);
void makefree(int);
void printing(int, int);
int place(int);
int power(int, int);

int main()
{
    int totsize, req, ch;
    cout << "\nBuddy System Requirements : ";
    cout << "\nEnter total size of memory: ";
    cin >> totsize;
    while (true)
    {
        cout << "\n1. Allocate process into memory\n2.Remove process from memory\n3.Tree structure for memory allocation map\n4.exit\nEnter choice : ";
        cin >> ch;
        switch (ch)
        {
        case 1:
            cout << "\nMemory Allocation : ";
            cout << "\nEnter size of process : ";
            cin >> req;
            segmentalloc(totsize, req);
            break;
        case 2:
            cout << "\nMemory Deallocation : ";
            cout << "\nEnter size of process to be removed : ";
            cin >> req;
            makefree(req);
            break;
        case 3:
            cout << "\nMemory Allocation Map : ";
            printing(totsize, 0);
            break;
        case 4:
            exit(0);

        default:
           cout<<"\nWrong input"<<endl;
           break;
        }
    }
}

void segmentalloc(int total, int req)
{
    int size = total, flevel = 0;

    if (req > size)
    {
        cout << "\nSystem does not have enough memory !";
        return;
    }

    while (1)
    {
        if (req < size && req > size / 2)
            break;
        else
        {
            size = size / 2;
            flevel++;
        }
    }

    int i;
    for (i = power(2, flevel) - 1; i <= (power(2, flevel + 1) - 2); i++)
    {
        if (tree[i] == 0 && place(i))
        {
            tree[i] = req;
            makedivided(i);
            cout << "\nSuccessful allocation !";
            break;
        }
    }
    if (i == power(2, flevel + 1) - 1)
        cout << "\nDoes not have enough memory !";
}

int place(int node)
{
    while (node != 0)
    {
        node = (node % 2 == 0) ? (node - 1) / 2 : node / 2;
        if (tree[node] > 1)
            return 0;
    }
    return 1;
}

void makedivided(int node)
{
    while (node != 0)
    {
        node = (node % 2 == 0) ? (node - 1) / 2 : node / 2;
        tree[node] = 1;
    }
}

void makefree(int req)
{
    int node = 0;

    while (1)
    {
        if (tree[node] == req)
            break;
        else
            node++;
    }

    tree[node] = 0;
    while (node != 0)
    {
        if (tree[node % 2 == 0 ? node - 1 : node + 1] == 0 && tree[node] == 0)
        {
            tree[(node % 2 == 0) ? (node - 1) / 2 : node / 2] = 0;
            node = (node % 2 == 0) ? (node - 1) / 2 : node / 2;
        }
        else
            break;
    }
}

void printing(int tot, int node)
{
    int perm = 0, llimit, ulimit, tab;

    if (node == 0)
        perm = 1;
    else if (node % 2 == 0)
        perm = tree[(node - 1) / 2] == 1 ? 1 : 0;
    else
        perm = tree[node / 2] == 1 ? 1 : 0;

    if (perm)
    {
        llimit = ulimit = tab = 0;
        cout << "\n";
        while (1)
        {
            if (node >= llimit && node <= ulimit)
                break;
            else
            {
                tab++;
                cout << "  ";
                llimit = ulimit + 1;
                ulimit = 2 * ulimit + 2;
            }
        }

        cout << tot / power(2, tab);
        if (tree[node] > 1)
            cout << " ---> Allocates " << tree[node];
        else if (tree[node] == 1)
            cout << " ---> Divided";
        else
            cout << " ---> Free";

        printing(tot, 2 * node + 1);
        printing(tot, 2 * node + 2);
    }
}

int power(int c, int p)
{
    int i, ans = 1;
    for (i = 0; i < p; i++)
        ans *= c;
    return ans;
}
