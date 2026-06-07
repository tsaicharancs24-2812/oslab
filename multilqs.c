#include <stdio.h>

int main()
{
    int ns, nu, i;
    int bt[20];

    printf("Enter number of System Processes: ");
    scanf("%d", &ns);

    printf("Enter Burst Time of System Processes:\n");
    for(i = 0; i < ns; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    printf("\nEnter number of User Processes: ");
    scanf("%d", &nu);

    printf("Enter Burst Time of User Processes:\n");
    for(i = 0; i < nu; i++)
    {
        printf("U%d: ", i + 1);
        scanf("%d", &bt[ns + i]);
    }

    printf("\nExecution Order:\n");

    printf("\nSystem Queue (Higher Priority):\n");
    for(i = 0; i < ns; i++)
    {
        printf("P%d executes for %d units\n", i + 1, bt[i]);
    }

    printf("\nUser Queue:\n");
    for(i = 0; i < nu; i++)
    {
        printf("U%d executes for %d units\n", i + 1, bt[ns + i]);
    }

    return 0;
}
