#include <stdio.h>

int main() {

    int pid[] = {0, 1, 2, 3, 4};
    int bt[] = {5, 4, 3, 2, 4};
    int at[] = {4, 6, 0, 7, 5};
    int n = sizeof(pid)/sizeof(pid[0]);

    int ct[5], tat[5], wt[5];
    int completed[5] = {0};
    int completedCount = 0;
    int currentTime = 0;

    float avgTAT = 0, avgWT = 0;

    while (completedCount < n) {
        int idx = -1;
        int minBT = 9999;

        for (int i = 0; i < n; i++) {
            if (at[i] <= currentTime && completed[i] == 0) {
                if (bt[i] < minBT) {
                    minBT = bt[i];
                    idx = i;
                }
                else if (bt[i] == minBT) {
                    if (at[i] < at[idx])
                        idx = i;
                }
            }
        }

        if (idx == -1) {
            currentTime++;
        } else {
            currentTime += bt[idx];
            ct[idx] = currentTime;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];

            avgTAT += tat[idx];
            avgWT += wt[idx];

            completed[idx] = 1;
            completedCount++;
        }
    }

    printf("--SJF Non-Preemptive Scheduling--\n\n");
    printf("PID\t AT\tBT\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
        pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Turnaround Time = %.2f", avgTAT);
    printf("\nAverage Waiting Time    = %.2f", avgWT);

    return 0;
}