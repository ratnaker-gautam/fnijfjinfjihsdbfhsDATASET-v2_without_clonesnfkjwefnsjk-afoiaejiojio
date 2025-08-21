//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t;
    srand(time(&t));

    int r = rand() % 4;

    switch(r)
    {
        case 0:
            printf("You hear a distant scream.\n");
            break;
        case 1:
            printf("A cold wind blows through the halls, extinguishing the candles.\n");
            break;
        case 2:
            printf("You see a ghostly figure wandering the corridors.\n");
            break;
        case 3:
            printf("The smell of decaying flesh fills your senses.\n");
            break;
    }

    printf("Suddenly, the lights flicker and go out.\n");

    sleep(1);

    printf("You hear footsteps approaching.\n");

    sleep(1);

    printf("The footsteps stop outside your room.\n");

    sleep(1);

    printf("You hear a knock at the door.\n");

    sleep(1);

    printf("You open the door to find a spectral entity standing there.\n");

    sleep(1);

    printf("The entity speaks, its voice dripping with despair.\n");

    sleep(1);

    printf("The entity disappears.\n");

    sleep(1);

    printf("You are left alone in the haunted house.\n");

    return;
}