//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2

int main()
{
    int weather[SIZE];
    int i, j, k;
    int sunnyCount = 0;
    int cloudyCount = 0;
    int rainyCount = 0;
    int totalCount = 0;

    srand(time(NULL));

    for(i = 0; i < SIZE; i++)
    {
        weather[i] = rand() % 3;
    }

    for(i = 0; i < SIZE; i++)
    {
        switch(weather[i])
        {
            case SUNNY:
                printf("Day %d is sunny.\n", i+1);
                sunnyCount++;
                break;
            case CLOUDY:
                printf("Day %d is cloudy.\n", i+1);
                cloudyCount++;
                break;
            case RAINY:
                printf("Day %d is rainy.\n", i+1);
                rainyCount++;
                break;
        }
    }

    printf("\nTotal sunny days: %d\n", sunnyCount);
    printf("Total cloudy days: %d\n", cloudyCount);
    printf("Total rainy days: %d\n", rainyCount);
    printf("Total days: %d\n", totalCount);

    return 0;
}