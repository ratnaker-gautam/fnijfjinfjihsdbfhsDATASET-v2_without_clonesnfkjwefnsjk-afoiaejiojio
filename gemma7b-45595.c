//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    srand(time(NULL));
    int r = rand() % 2;

    printf("You hear a rustle in the hallway...\n");

    if (r == 0)
    {
        printf("Suddenly, a cold hand brushes against your back.\n");
    }
    else
    {
        printf("You hear a disembodied voice whispering your name.\n");
    }

    printf("Fear grips you as you turn to flee, but the doors are all bolted shut.\n");

    r = rand() % 3;

    if (r == 0)
    {
        printf("You see a ghostly figure standing in the center of the room.\n");
    }
    else if (r == 1)
    {
        printf("A cold wind blows through the house, extinguishing all the lights.\n");
    }
    else
    {
        printf("You hear the sound of your own heartbeat echoing through the halls.\n");
    }

    printf("The air is thick with the scent of decay and blood.\n");

    r = rand() % 2;

    if (r == 0)
    {
        printf("You hear the sound of a chain being broken.\n");
    }
    else
    {
        printf("A loud crash echoes through the house.\n");
    }

    printf("You feel a cold hand on your shoulder. You turn to face your killer, but there is nothing there.\n");

    printf("You are trapped in the haunted house, alone and afraid.\n");

    r = rand() % 2;

    if (r == 0)
    {
        printf("You hear the sound of your own voice echoing through the halls.\n");
    }
    else
    {
        printf("You hear the sound of a clock ticking. Time is running out.\n");
    }

    printf("You hear footsteps approaching. You are trapped in the haunted house, with nowhere to go.\n");

    return;
}