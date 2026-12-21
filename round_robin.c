#include <stdio.h>
int main()
{
    int n, tq;
    int i, time = 0, completed = 0;
    int remaining[20];
    int arrival[20], burst[20];
    int completion[20], turnaround[20], waiting[20];
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter Time Quantum: ");
    scanf("%d", &tq);
    // Input process details
    for (i = 0; i < n; i++)
    {
        printf("\nProcess P%d\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &arrival[i]);
        printf("Burst Time: ");
        scanf("%d", &burst[i]);
        remaining[i] = burst[i];
    }
    // Round Robin Scheduling
    while (completed < n)
    {
        int process_found = 0;
        for (i = 0; i < n; i++)
        {
            // Process has arrived and is not completed
            if (arrival[i] <= time && remaining[i] > 0)
            {
                process_found = 1;
                // Execute for Time Quantum
                if (remaining[i] > tq)
                {
                    time = time + tq;
                    remaining[i] = remaining[i] - tq;
                }
                else
                {
                    time = time + remaining[i];
                    remaining[i] = 0;
                    completion[i] = time;
                    completed++;
                }
            }
        }
        // CPU is idle if no process has arrived
        if (process_found == 0)
        {
            time++;
        }
    }
    // Calculate TAT and WT
    float total_waiting = 0;
    float total_turnaround = 0;
    for (i = 0; i < n; i++)
    {
        turnaround[i] = completion[i] - arrival[i];
        waiting[i] = turnaround[i] - burst[i];
        total_turnaround += turnaround[i];
        total_waiting += waiting[i];
    }
    // Display results
    printf("\n\n---------------------------------------------------------");
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT");
    printf("\n---------------------------------------------------------");
    for (i = 0; i < n; i++)
    {
        printf("\nP%d\t%d\t%d\t%d\t%d\t%d",
               i + 1,
               arrival[i],
               burst[i],
               completion[i],
               turnaround[i],
               waiting[i]);
    }
    printf("\n---------------------------------------------------------");
    printf("\nAverage Turnaround Time = %.2f",
           total_turnaround / n);
    printf("\nAverage Waiting Time = %.2f\n",
           total_waiting / n);
    return 0;
}