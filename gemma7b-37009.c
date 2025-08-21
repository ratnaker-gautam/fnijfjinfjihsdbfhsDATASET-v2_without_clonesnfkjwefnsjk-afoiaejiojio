//Gemma-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int alien_invasion_probability()
{
    srand(time(NULL));
    int alien_arrival_chance = rand() % 100;

    if (alien_arrival_chance < 20)
    {
        return 0;
    }
    else if (alien_arrival_chance < 40)
    {
        return 1;
    }
    else if (alien_arrival_chance < 60)
    {
        return 2;
    }
    else if (alien_arrival_chance < 80)
    {
        return 3;
    }
    else
    {
        return 4;
    }
}

int main()
{
    int probability = alien_invasion_probability();

    switch (probability)
    {
        case 0:
            printf("No alien invasion today.\n");
            break;
        case 1:
            printf("Low alien invasion probability.\n");
            break;
        case 2:
            printf("Moderate alien invasion probability.\n");
            break;
        case 3:
            printf("High alien invasion probability.\n");
            break;
        case 4:
            printf("Extreme alien invasion probability.\n");
            break;
    }

    return 0;
}