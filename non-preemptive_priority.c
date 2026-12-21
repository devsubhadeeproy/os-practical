#include<stdio.h>

int main()
{
    int i, j, n, temp;
    int priority[20], bt[20], p[20], wt[20], tat[20];

    float avg_wt=0, avg_tat=0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);
    printf("Enter the priority and burst time for each process:\n");
    for(i=0;i<n;i++){
        p[i]=i+1;
        scanf("%d %d", &priority[i], &bt[i]);
        p[i]=i+1;
    }

    for(i=0;i<n+1;i++){
        for(j=i+1;j<n;j++){
            if(priority[i]>priority[j]){
                temp=priority[i];
                priority[i]=priority[j];
                priority[j]=temp;

                temp=bt[i];
                bt[i]=bt[j];
                bt[j]=temp;

                temp=p[i];
                p[i]=p[j];
                p[j]=temp;
            }
        }
    }

    wt[0]=0;
    for(i=1;i<n;i++){
        wt[i]=wt[i-1]+bt[i-1];
        avg_wt+=wt[i];
    }

    for(i=0;i<n;i++){
        tat[i]=wt[i]+bt[i];
        avg_tat+=tat[i];
    }

    printf("\nProcess\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for(i=0;i<n;i++){
        printf("P%d\t%d\t\t%d\t\t%d\t\t%d\n", p[i], priority[i], bt[i], wt[i], tat[i]);
    }
    printf("Average Waiting Time: %.2f\n", avg_wt/n);
    printf("Average Turnaround Time: %.2f\n", avg_tat/n);
    return 0;
}
