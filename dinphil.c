#include <stdio.h>
#include <stdlib.h>

#define N 5
#define THINKING 0
#define HUNGRY 1
#define EATING 2

int state[N];
int mutex = 1;

int wait(int s)
{
    return --s;
}

int signal(int s)
{
    return ++s;
}

void take_fork(int ph)
{
    if(state[ph] == HUNGRY &&
       state[(ph + 4) % N] != EATING &&
       state[(ph + 1) % N] != EATING)
    {
        state[ph] = EATING;

        printf("Philosopher %d takes forks %d and %d\n",
               ph + 1, (ph + 4) % N + 1, ph + 1);

        printf("Philosopher %d is Eating\n", ph + 1);
    }
}

void put_fork(int ph)
{
    state[ph] = THINKING;

    printf("Philosopher %d puts forks %d and %d down\n",
           ph + 1, (ph + 4) % N + 1, ph + 1);

    printf("Philosopher %d is Thinking\n", ph + 1);
}

void philosopher(int ph)
{
    mutex = wait(mutex);

    state[ph] = HUNGRY;
    printf("Philosopher %d is Hungry\n", ph + 1);

    take_fork(ph);

    mutex = signal(mutex);

    put_fork(ph);
}

int main()
{
    int i;

    for(i = 0; i < N; i++)
        state[i] = THINKING;

    for(i = 0; i < N; i++)
    {
        printf("\n--- Philosopher %d ---\n", i + 1);
        philosopher(i);
    }

    return 0;
}
