#include <stdio.h>
int main()
{
    int pid[] = {1, 2, 3};
    int n = sizeof pid / sizeof pid[0];

    // Burst time of all processes
    int bt[] = {10, 5, 8};
    int ct[n], wt[n], tat[n];

    // Time quantum
    int quantum = 2;

    int rem_bt[n];

    for (int i = 0; i < n; i++)
        rem_bt[i] = bt[i];

    int t = 0; // Current time

    // Keep traversing processes in round robin manner
    // until all of them are not done.
    while (1)
    {
        int done = 1;

        // Traverse all processes one by one repeatedly
        for (int i = 0; i < n; i++)
        {
            // If burst time of a process is greater than 0
            // then only need to process further
            if (rem_bt[i] > 0)
            {
                done = 0; // There is a pending process

                if (rem_bt[i] > quantum)
                {
                    // Increase the value of t i.e. shows
                    // how much time a process has been processed
                    t += quantum;

                    // Decrease the burst_time of current process
                    // by quantum
                    rem_bt[i] -= quantum;
                }

                // If burst time is smaller than or equal to
                // quantum. Last cycle for this process
                else
                {
                    // Increase the value of t i.e. shows
                    // how much time a process has been processed
                    t = t + rem_bt[i];
                    ct[i] = t;

                    // Waiting time is current time minus time
                    // used by this process
                    wt[i] = ct[i] - bt[i];

                    // As the process gets fully executed
                    // make its remaining burst time = 0
                    rem_bt[i] = 0;
                }
            }
        }

        // If all processes are done
        if (done == 1)
            break;
    }

    // calculating turnaround time by adding
    // bt[i] + wt[i]
    for (int i = 0; i < n; i++)
        tat[i] = bt[i] + wt[i];


    // Function to calculate average time
    int total_wt = 0, total_tat = 0;
    
    
    for(int i = 0; i < n; i++){
        total_wt = total_wt + wt[i];
        total_tat = total_tat + tat[i];
    }

    printf("-- Round Robin Scheduling --\n\n");

    printf("PID\tBT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {

        printf("%d\t%d\t%d\t%d\n",
               pid[i],
               bt[i],
               tat[i],
               wt[i]);
    }
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;

    printf("Average waiting time = %.2f\n", avg_wt);
    printf("Average turn around time = %.2f", avg_tat);
    
    
    return 0;

}
