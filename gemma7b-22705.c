//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void dance_with_the_devil(int n)
{
    int i, j, k, l, m, devil_number, score = 0, multiplier = 1, is_devil_active = 1;
    time_t start_time, end_time, elapsed_time;
    char message[256];

    start_time = time(NULL);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            for (k = 0; k < n; k++)
            {
                for (l = 0; l < n; l++)
                {
                    for (m = 0; m < n; m++)
                    {
                        devil_number = rand() % 10;
                        score += devil_number * multiplier;
                        if (score % 1000 == 0)
                        {
                            multiplier *= 2;
                        }
                        if (score % 10000 == 0)
                        {
                            is_devil_active = 0;
                        }
                    }
                }
            }
        }
    }

    end_time = time(NULL);
    elapsed_time = end_time - start_time;

    sprintf(message, "You scored %d points in %d seconds!", score, elapsed_time);
    printf("%s\n", message);

    if (is_devil_active)
    {
        printf("The devil is still active!\n");
    }
}

int main()
{
    dance_with_the_devil(1000);
    return 0;
}