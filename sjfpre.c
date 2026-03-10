#include <stdio.h>

int main() {
    int n, at[10], bt[10], rt[10], ct[10], wt[10], tat[10];
    int time = 0, completed = 0, min_bt, shortest;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i=0;i<n;i++){
        printf("Enter Arrival Time and Burst Time for P%d: ", i+1);
        scanf("%d %d",&at[i],&bt[i]);
        rt[i] = bt[i];
    }

    while(completed < n){
        min_bt = 9999;
        shortest = -1;

        for(int i=0;i<n;i++){
            if(at[i] <= time && rt[i] > 0 && rt[i] < min_bt){
                min_bt = rt[i];
                shortest = i;
            }
        }

        if(shortest == -1){
            time++;
            continue;
        }

        rt[shortest]--;
        time++;

        if(rt[shortest] == 0){
            completed++;
            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];

            total_wt += wt[shortest];
            total_tat += tat[shortest];
        }
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i=0;i<n;i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        i+1,at[i],bt[i],ct[i],tat[i],wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
