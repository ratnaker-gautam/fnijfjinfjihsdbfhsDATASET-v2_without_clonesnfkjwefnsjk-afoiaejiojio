//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int r, t, i, j, k, h, w, d;
    srand(time(NULL));

    printf("You are alone in a haunted house.\n");
    printf("The only sound is your breathing and the ticking clock.\n");

    h = rand() % 10 + 1;
    w = rand() % 5 + 1;
    d = rand() % 3 + 1;

    printf("Suddenly, a door creaks open...\n");

    r = rand() % 2;
    if (r == 0)
    {
        printf("It is the front door. You hear a cold wind blowing through it.\n");
    }
    else
    {
        printf("It is the back door. You hear a distant scream.\n");
    }

    t = rand() % h;
    for (i = 0; i < t; i++)
    {
        printf("You hear footsteps in the hallway.\n");
    }

    j = rand() % w;
    for (i = 0; i < j; i++)
    {
        printf("You hear voices talking in the kitchen.\n");
    }

    k = rand() % d;
    for (i = 0; i < k; i++)
    {
        printf("You see a ghostly figure moving around the living room.\n");
    }

    printf("The house is silent now. You are alone again.\n");

    return;
}