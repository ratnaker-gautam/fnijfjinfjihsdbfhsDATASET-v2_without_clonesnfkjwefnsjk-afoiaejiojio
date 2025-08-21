//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STARS 1000

void main()
{
    int numStars = MAX_STARS;
    int i, j;
    int x, y;
    int seed = time(NULL);

    srand(seed);

    printf("Preparing for stellar dance...\n");
    sleep(1);

    printf("Creating celestial tapestry...\n");
    for(i = 0; i < numStars; i++)
    {
        x = rand() % 1000;
        y = rand() % 1000;

        printf("*\n");
        printf("   *  /|\n");
        printf("     \\_)  *\n");
        printf("       \\___)  *\n");
    }

    printf("Behold, the cosmic ballet!\n");
    sleep(2);

    printf("Stars twinkle and dance...\n");
    for(i = 0; i < numStars; i++)
    {
        x = rand() % 1000;
        y = rand() % 1000;

        printf("*\n");
        printf("   *  /|\n");
        printf("     \\_)  *\n");
        printf("       \\___)  *\n");
    }

    printf("The celestial tapestry fades...\n");
    sleep(1);

    printf("Goodnight, traveler.\n");

    return 0;
}