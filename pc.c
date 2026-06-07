#include <stdio.h>
#include <stdlib.h>

int mutex = 1;
int full = 0;
int empty;
int buffer = 0;

int wait(int s)
{
    return --s;
}

int signal(int s)
{
    return ++s;
}

void producer()
{
    mutex = wait(mutex);
    full = signal(full);
    empty = wait(empty);

    buffer++;
    printf("Producer produced item %d\n", buffer);

    mutex = signal(mutex);
}

void consumer()
{
    mutex = wait(mutex);
    full = wait(full);
    empty = signal(empty);

    printf("Consumer consumed item %d\n", buffer);
    buffer--;

    mutex = signal(mutex);
}

int main()
{
    int choice, n;

    printf("Enter buffer size: ");
    scanf("%d", &n);

    empty = n;

    while (1)
    {
        printf("\n1. Produce");
        printf("\n2. Consume");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if ((mutex == 1) && (empty != 0))
                    producer();
                else
                    printf("Buffer Full!\n");
                break;

            case 2:
                if ((mutex == 1) && (full != 0))
                    consumer();
                else
                    printf("Buffer Empty!\n");
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}
