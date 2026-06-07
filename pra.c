#include <stdio.h>

void fifo(int pages[], int n, int f)
{
    int frame[10], i, j, pos = 0, faults = 0, found;

    for(i = 0; i < f; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++)
    {
        found = 0;

        for(j = 0; j < f; j++)
        {
            if(frame[j] == pages[i])
            {
                found = 1;
                break;
            }
        }

        if(!found)
        {
            frame[pos] = pages[i];
            pos = (pos + 1) % f;
            faults++;
        }
    }

    printf("FIFO Page Faults = %d\n", faults);
}

void optimal(int pages[], int n, int f)
{
    int frame[10], faults = 0;
    int i, j, k, found;

    for(i = 0; i < f; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++)
    {
        found = 0;

        for(j = 0; j < f; j++)
        {
            if(frame[j] == pages[i])
            {
                found = 1;
                break;
            }
        }

        if(!found)
        {
            int pos = -1;

            for(j = 0; j < f; j++)
            {
                if(frame[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            if(pos == -1)
            {
                int farthest = i + 1;

                for(j = 0; j < f; j++)
                {
                    int next = n;

                    for(k = i + 1; k < n; k++)
                    {
                        if(frame[j] == pages[k])
                        {
                            next = k;
                            break;
                        }
                    }

                    if(next > farthest)
                    {
                        farthest = next;
                        pos = j;
                    }
                }
            }

            frame[pos] = pages[i];
            faults++;
        }
    }

    printf("Optimal Page Faults = %d\n", faults);
}

void lru(int pages[], int n, int f)
{
    int frame[10], time[10];
    int i, j, faults = 0, count = 0, found;

    for(i = 0; i < f; i++)
    {
        frame[i] = -1;
        time[i] = 0;
    }

    for(i = 0; i < n; i++)
    {
        found = 0;

        for(j = 0; j < f; j++)
        {
            if(frame[j] == pages[i])
            {
                count++;
                time[j] = count;
                found = 1;
                break;
            }
        }

        if(!found)
        {
            int pos = 0;

            for(j = 1; j < f; j++)
            {
                if(time[j] < time[pos])
                    pos = j;
            }

            for(j = 0; j < f; j++)
            {
                if(frame[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            frame[pos] = pages[i];
            count++;
            time[pos] = count;
            faults++;
        }
    }

    printf("LRU Page Faults = %d\n", faults);
}

int main()
{
    int pages[50], n, f, i;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string: ");
    for(i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    fifo(pages, n, f);
    optimal(pages, n, f);
    lru(pages, n, f);

    return 0;
}
