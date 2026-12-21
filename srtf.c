#include <stdio.h>

int main()
{
    int completed = 0;
    int n, i;
    int time = 0;
    int min_rt;
    int shortest;
    int at[20], bt[20], rt[20], ct[20], tat[20], wt[20];

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival time and burst time for process %d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    while (completed < n)
    {
        min_rt = 9999;
        shortest = -1;

        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && rt[i] > 0)
            {
                if (rt[i] < min_rt)
                {
                    min_rt = rt[i];
                    shortest = i;
                }
            }
            
        }
        if (shortest == -1)
            {
                time++;
                continue;
            }
        rt[shortest]--;
        time++;
        if (rt[shortest] == 0)
        {
            completed++;
            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    printf("\nProcess\tArrival Time\tBurst Time\tCompletion Time\tTurnaround Time\tWaiting Time\n");
    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}