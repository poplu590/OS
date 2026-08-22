#include <stdio.h>
int main(){
    int pid[] = {1, 2, 3};
    int n = 3;
    int bt[] = {7, 4, 9};
    int q = 3;
    int wt[n], ct[n], tat[n], rem_bt[n];
    float avgTAT = 0, avgWT = 0;
    int t = 0;

    for(int i = 0; i < n; i++){
        rem_bt[i] = bt[i];
    }
    
    while(1){
        int done = 1;
        for(int i = 0; i < n; i++){
            if(rem_bt[i] > 0){
                done = 0;
                if(rem_bt[i] > q){
                    rem_bt[i] -= q;
                    t += q;
                }else {
                    t += rem_bt[i];
                    rem_bt[i] = 0;
                    ct[i] = t;
                    wt[i] = ct[i] - bt[i];
                    tat[i] = bt[i] + wt[i];
                    avgWT += wt[i];
                    avgTAT += tat[i];
                }
            }
        }
        if(done == 1){
            break;
        }
    }


    printf("--Round Robin Scheduling--\n\n");
    printf("PID\tBT\tTAT\tWT\n");

    for(int i = 0; i < n; i++){
        printf("%d\t%d\t%d\t%d\t\n", pid[i], bt[i], tat[i], wt[i]);
    }
    avgTAT /= n;
    avgWT /= n;
    printf("\nAverage Turnaround Time = %.2f", avgTAT);
    printf("\nAverage Waiting Time    = %.2f", avgWT);
}
