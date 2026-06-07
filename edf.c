#include <stdio.h>

struct Task
{
    int id;
    int et;
    int deadline;
    int remaining;
};

int main()
{
    int n, i, t;

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    struct Task task[10];

    int maxDeadline = 0;

    for(i = 0; i < n; i++)
    {
        task[i].id = i + 1;

        printf("\nTask %d\n", i + 1);

        printf("Enter Execution Time: ");
        scanf("%d", &task[i].et);

        printf("Enter Deadline: ");
        scanf("%d", &task[i].deadline);

        task[i].remaining = task[i].et;

        if(task[i].deadline > maxDeadline)
            maxDeadline = task[i].deadline;
    }

    printf("\nGantt Chart:\n|");

    for(t = 0; t < maxDeadline; t++)
    {
        int selected = -1;

        for(i = 0; i < n; i++)
        {
            if(task[i].remaining > 0)
            {
                if(selected == -1 ||
                   task[i].deadline < task[selected].deadline)
                {
                    selected = i;
                }
            }
        }

        if(selected != -1)
        {
            printf(" T%d |", task[selected].id);
            task[selected].remaining--;
        }
        else
        {
            printf(" IDLE |");
        }
    }

    printf("\n0");

    for(t = 1; t <= maxDeadline; t++)
    {
        printf(" %4d", t);
    }

    printf("\n");

    return 0;
}
