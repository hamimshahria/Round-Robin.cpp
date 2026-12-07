#include <iostream>
#include <queue>
using namespace std;
int main()
{
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    int at[20], bt[20], rt[20], ct[20], wt[20], tat[20];
    for(int i = 0; i < n; i++)
    {
        cout << "Enter Arrival Time and Burst Time for P" << i + 1 << ": \n";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];
    }
    cout << "Enter Time Quantum: ";
    cin >> tq;
    queue<int> q;
    bool inQueue[20] = {false};
    int time = 0, done = 0;
    while(done < n)


    {        for(int i = 0; i < n; i++)
        {
            if(at[i] <= time && !inQueue[i] && rt[i] > 0)
            {
                q.push(i);
                inQueue[i] = true;
            }
        }
        if(q.empty())
        {
            time++;
            continue;
        }
        int p = q.front();
        q.pop();
        if(rt[p] > tq)
        {
            time += tq;
            rt[p] -= tq;
        }
        else
        {
            time += rt[p];
            rt[p] = 0;
            ct[p] = time;
            done++;
        }
        for(int i = 0; i < n; i++)
        {
            if(at[i] <= time && !inQueue[i] && rt[i] > 0)
            {
                q.push(i);
                inQueue[i] = true;
            }
        }
        if(rt[p] > 0)
            q.push(p);
    }
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }
    return 0;
}
