#include <stdio.h>
void FCFS(int AT[], int BT[], int n)
{
    int WT[n], TAT[n], CT[n];
    float Total_WT = 0.0, Total_TAT = 0.0;

    CT[0] = AT[0] + BT[0];
    TAT[0] = CT[0] - AT[0];
    WT[0] = TAT[0] - BT[0];

    for (int i = 1; i < n; i++)
    {
        if (CT[i - 1] < AT[i])
        {
            CT[i] = AT[i] + BT[i];
        }
        else
        {
            CT[i] = CT[i - 1] + BT[i];
        }
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
    }

    for (int i = 0; i < n; i++)
    {
        Total_WT += WT[i];
        Total_TAT += TAT[i];
    }

    printf("Process\tArrival Time\tBurst Time\tCompletion Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++)
    {
        printf("%5d\t%5d\t\t%5d\t\t%5d\t\t%5d\t\t%5d\n", i + 1, AT[i], BT[i], CT[i], WT[i], TAT[i]);
    }

    printf("\nAverage Waiting Time: %f\n", Total_WT / n);
    printf("Average Turnaround Time: %f\n", Total_TAT / n);

    printf("\nGantt Chart:\n");
      printf("%d -",AT[0]);
    for (int i = 0; i < n; i++)
    {
        printf("P%d%3d -",i + 1, CT[i]);
    }
    printf("\n0");
}

int main()
{
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int AT[n], BT[n];

    printf("Enter the Arrival Time and Burst Time for each process:\n");
    for (int i = 0; i < n; i++)
    {
        printf("Process %d Arrival Time: ", i + 1);
        scanf("%d", &AT[i]);
        printf("Process %d Burst Time: ", i + 1);
        scanf("%d", &BT[i]);
    }

    FCFS(AT, BT, n);

    return 0;
}