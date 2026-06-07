#include <stdio.h>

struct Task
{
    int id;
    int share;
};

int main()
{
    int n, i, j;
    int totalShare = 0;

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    struct Task task[10];

    for(i = 0; i < n; i++)
    {
        task[i].id = i + 1;

        printf("Enter share for Task %d: ", i + 1);
        scanf("%d", &task[i].share);

        totalShare += task[i].share;
    }

    printf("\nCPU Allocation:\n");

    for(i = 0; i < n; i++)
    {
        float percent =
            (task[i].share * 100.0) / totalShare;

        printf("Task %d = %.2f%% CPU Time\n",
               task[i].id, percent);
    }

    printf("\nGantt Chart:\n|");

    int time = 0;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < task[i].share; j++)
        {
            printf(" T%d |", task[i].id);
            time++;
        }
    }

    printf("\n0");

    for(i = 1; i <= time; i++)
    {
        printf(" %4d", i);
    }

    printf("\n");

    return 0;
}
