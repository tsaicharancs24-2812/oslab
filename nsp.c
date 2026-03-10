#include <stdio.h>

int main(){
    int n, at[10], bt[10], rt[10], pr[10];
    int ct[10], wt[10], tat[10];
    int time = 0, completed = 0, highest, idx;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        printf("Enter AT BT Priority for P%d: ",i+1);
        scanf("%d %d %d",&at[i],&bt[i],&pr[i]);
        rt[i] = bt[i];
    }

    while(completed < n){
        highest = 999;
        idx = -1;

        for(int i=0;i<n;i++){
            if(at[i] <= time && rt[i] > 0){
                if(pr[i] < highest){
                    highest = pr[i];
                    idx = i;
                }
            }
        }

        if(idx == -1){
            time++;
            continue;
        }

        rt[idx]--;
        time++;

        if(rt[idx] == 0){
            completed++;

            ct[idx] = time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];

            total_wt += wt[idx];
            total_tat += tat[idx];
        }
    }

    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for(int i=0;i<n;i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i+1,at[i],bt[i],pr[i],ct[i],tat[i],wt[i]);
    }

    printf("\nAverage WT = %.2f", total_wt/n);
    printf("\nAverage TAT = %.2f\n", total_tat/n);

    return 0;
}
