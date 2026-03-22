#include <stdio.h>

int main() {
    int n, i;

    printf("Enter total number of processes: ");
    scanf("%d", &n);

    int bt[n], type[n];
    int wt[n], tat[n];

    printf("Enter burst time and type (1-System, 2-User):\n");
    for(i = 0; i < n; i++) {
        printf("Process %d: ", i+1);
        scanf("%d %d", &bt[i], &type[i]);
    }

    int time = 0;

    // System processes first
    for(i = 0; i < n; i++) {
        if(type[i] == 1) {
            wt[i] = time;
            time += bt[i];
            tat[i] = time;
        }
    }
    for(i = 0; i < n; i++) {
        if(type[i] == 2) {
            wt[i] = time;
            time += bt[i];
            tat[i] = time;
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nProcess\tType\tBT\tWT\tTAT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i+1, type[i], bt[i], wt[i], tat[i]);
        total_wt += wt[i];
        total_tat += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
