#include <stdio.h>

int main()
{
    int n, i, j;
    int bt[20], p[20], wt[20], tat[20], temp;
    
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter burst time for each process:\n");
    for(i=0;i<n;i++)
    {
        p[i] = i+1; // Process ID
        printf("Enter Burst Time for process %d", p[i]);
        scanf("%d", &bt[i]);
    }

    //Sort process according to their burst time in asscending order
    for (i = 0; i < n-1; i++)
    {
        for(j=i+1;j<n;j++)
        {
            if(bt[i]>bt[j])
            {
                //Swap Burst Time
                temp=bt[i];
                bt[i]=bt[j];
                bt[j]=temp;

                //Swap Process ID
                temp=p[i];
                p[i]=p[j];
                p[j]=temp;
            }
        }
    }

    //Calculate waiting time
    wt[0]=0; //waiting time for first process is 0

    for(i=1;i<n;i++)
    {
        wt[i]=wt[i-1]+bt[i-1];
    }

    //Calculate turnaround time]
    for(i=0;i<n;i++)
    {
        tat[i]=wt[i]+bt[i];
    }

    //Display results
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for(i=0;i<n;i++)
    {
        printf("P%d\t%d\t\t%d\t\t%d\n",p[i],bt[i],wt[i],tat[i]);
    }
    return 0;
}
