#include <stdio.h>
struct Process
{
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};
int main()
{
    int n, time = 0, completed = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[n];
    // Input
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        printf("\nProcess P%d\n", p[i].pid);
        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst);
        printf("Priority (smaller number = higher priority): ");
        scanf("%d", &p[i].priority);
        p[i].remaining = p[i].burst;
    }
    // Preemptive Priority Scheduling
    while (completed < n)
    {
        int selected = -1;
        int highestPriority = 999999;
        // Find highest-priority arrived process
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0)
            {
                if (p[i].priority < highestPriority)
                {
                    highestPriority = p[i].priority;
                    selected = i;
                }
            }
        }
        // No process has arrived
        if (selected == -1)
        {
            time++;
            continue;
        }
        // Execute selected process for 1 time unit
        p[selected].remaining--;
        time++;
        // Process completed
        if (p[selected].remaining == 0)
        {
            p[selected].completion = time;
            completed++;
        }
    }
    // Calculate TAT and WT
    float totalWT = 0, totalTAT = 0;
    for (int i = 0; i < n; i++)
    {
        p[i].turnaround =
            p[i].completion - p[i].arrival;
        p[i].waiting =
            p[i].turnaround - p[i].burst;
        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
    }
    // Display result
    printf("\n\n----------------------------------------------------------");
    printf("\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT");
    printf("\n----------------------------------------------------------");
    for (int i = 0; i < n; i++)
    {
        printf("\nP%d\t%d\t%d\t%d\t\t%d\t%d\t%d",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].priority,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);
    }
    printf("\n----------------------------------------------------------");
    printf("\nAverage Turnaround Time = %.2f",
           totalTAT / n);
    printf("\nAverage Waiting Time = %.2f\n",
           totalWT / n);
    return 0;
}
