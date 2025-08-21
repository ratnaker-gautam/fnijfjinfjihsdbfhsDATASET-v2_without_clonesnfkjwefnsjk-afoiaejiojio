//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UNIVERSE_SIZE 1000000
#define PLANET_LIMIT 1000
#define YEAR 365
#define LIFESPAN 100

int planet_count = 0;
int planets[PLANET_LIMIT];

int main()
{
    srand(time(NULL));

    printf("Initializing universe...\n");
    for (int i = 0; i < UNIVERSE_SIZE; i++)
    {
        planets[i] = rand() % PLANET_LIMIT;
    }

    int year = 0;
    while (year < LIFESPAN)
    {
        printf("\nYear %d:\n", year);
        int invasion_count = 0;

        for (int i = 0; i < UNIVERSE_SIZE; i++)
        {
            if (planets[i] > 0)
            {
                invasion_count++;
            }
        }

        double invasion_probability = (double) invasion_count / UNIVERSE_SIZE;
        printf("Invasion probability: %.2f%%\n", invasion_probability * 100);

        planet_count = 0;
        for (int i = 0; i < UNIVERSE_SIZE; i++)
        {
            if (planets[i] > 0)
            {
                planet_count++;
            }
        }

        if (planet_count == 0)
        {
            printf("All planets have been invaded!\n");
            break;
        }

        year++;
    }

    return 0;
}