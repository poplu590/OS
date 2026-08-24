#include <stdio.h>
int main(){
    int pro[] = {0, 1, 2, 3, 4};
    int sor_idx[]= {0, 1, 2, 3, 4};
    int bt[] = {5, 4, 3, 2, 4};
    int at[] = {4, 6, 0, 7, 5};
    int n = 5;

    for(int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if(at[sor_idx[i]] > at[sor_idx[j]]) {
                int temp = sor_idx[i];
                sor_idx[i] = sor_idx[j];
                sor_idx[j] = temp;
            }
        }
    }   
    int currentTime = 0;
    int ct[n], tat[n], wt[n];
    
    for(int i = 0; i < n; i++){
        int pr = sor_idx[i];
        if(currentTime < at[pr]) {
            currentTime = at[pr];
        }
        currentTime = currentTime + bt[pr];
        ct[pr] = currentTime;
        tat[pr] = ct[pr] - at[pr];
        wt[pr] = tat[pr] - bt[pr];
    }

    for (int i = 0; i < n; i++) {
        printf("Process %d:\n",i);
        printf("Completion Time: %d; Waiting Time: %d; Turnaround Time: %d;\n",ct[i],tat[i],wt[i]);
    }

    float avg_tat = 0, avg_wt = 0;

    for (int i = 0; i < n; i++) {
        avg_tat += tat[i];
        avg_wt += wt[i];
    }

    avg_tat /= n;
    avg_wt /= n;

    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);
    printf("Average Waiting Time = %.2f\n", avg_wt);

    return 0;
}


