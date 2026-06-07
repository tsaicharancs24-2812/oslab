#include <stdio.h>

struct Task
{
    int id;
    int et;
    int period;
    int remaining;
};

int gcd(int a, int b)
{
    while(b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int lcm(int a, int b)
{
    return (a * b) / gcd(a, b);
}

int main()
{
    int n, i, t;

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    struct Task task[10];

    for(i = 0; i < n; i++)
    {
        task[i].id = i + 1;

        printf("\nTask %d\n", i + 1);

        printf("Enter Execution Time: ");
        scanf("%d", &task[i].et);

        printf("Enter Period: ");
        scanf("%d", &task[i].period);

        task[i].remaining = 0;
    }

    int hyperperiod = task[0].period;

    for(i = 1; i < n; i++)
    {
        hyperperiod = lcm(hyperperiod, task[i].period);
    }

    printf("\nHyperperiod (LCM) = %d\n", hyperperiod);

    printf("\nGantt Chart:\n|");

    for(t = 0; t < hyperperiod; t++)
    {
        for(i = 0; i < n; i++)
        {
            if(t % task[i].period == 0)
            {
                task[i].remaining = task[i].et;
            }
        }

        int selected = -1;

        for(i = 0; i < n; i++)
        {
            if(task[i].remaining > 0)
            {
                if(selected == -1 ||
                   task[i].period < task[selected].period)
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

    for(t = 1; t <= hyperperiod; t++)
    {
        printf(" %4d", t);
    }

    return 0;
}
