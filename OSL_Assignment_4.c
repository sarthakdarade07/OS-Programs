#include <stdio.h>
#include <limits.h>

int main() {
    int n, i, time = 0, completed = 0, shortest = -1;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], at[n], bt[n], rt[n], ct[n], tat[n], wt[n];
    int is_completed[n];

    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", pid[i]);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i]; // Remaining time
        is_completed[i] = 0;
    }

    //  Gantt chart 
    int timeline[1000], timeline_len = 0;

    while (completed != n) {
        int min_rt = INT_MAX;
        shortest = -1;

        // Find process with shortest remaining time at current time
        for (i = 0; i < n; i++) {
            if (at[i] <= time && is_completed[i] == 0 && rt[i] < min_rt && rt[i] > 0) {
                min_rt = rt[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            timeline[timeline_len++] = -1;
            time++;
            continue;
        }

        // Execute process for 1 time unit
        rt[shortest]--;
        timeline[timeline_len++] = pid[shortest];
        time++;

        //  if finished
        if (rt[shortest] == 0) {
            is_completed[shortest] = 1;
            completed++;

            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    // Calculate averages
    float avg_wait = 0, avg_turnaround = 0;
    for (i = 0; i < n; i++) {
        avg_wait += wt[i];
        avg_turnaround += tat[i];
    }
    avg_wait /= n;
    avg_turnaround /= n;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time: %.2f", avg_wait);
    printf("\nAverage Turnaround Time: %.2f\n", avg_turnaround);

   
    printf("\nGantt Chart:\n");
    // Process Id
    for (i = 0; i < timeline_len;) {
        int j = i + 1;
        while (j < timeline_len && timeline[j] == timeline[i]) j++;

        if (timeline[i] == -1)
            printf("  IDLE  |");
        else
            printf("   P%d   |", timeline[i]);

        i = j;
    }

   

    // Time 
    printf("\n0");
    for (i = 0; i < timeline_len;) {
        int j = i + 1;
        while (j < timeline_len && timeline[j] == timeline[i]) j++;
        printf("       %d", j);
        i = j;
    }
    printf("\n");

    return 0;
}