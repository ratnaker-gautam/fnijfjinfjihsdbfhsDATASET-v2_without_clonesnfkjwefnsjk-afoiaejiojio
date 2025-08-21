//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void haunted_house(void)
{
    srand(time(NULL));
    int random_sound = rand() % 5;
    switch (random_sound)
    {
        case 0:
            printf("Sound of footsteps approaching...\n");
            break;
        case 1:
            printf("Screaming...\n");
            break;
        case 2:
            printf("The door slams shut...\n");
            break;
        case 3:
            printf("A chilling whine...\n");
            break;
        case 4:
            printf("A ghostly moan...\n");
            break;
    }

    int random_event = rand() % 3;
    switch (random_event)
    {
        case 0:
            printf("The lights flicker...\n");
            break;
        case 1:
            printf("The wind howls...\n");
            break;
        case 2:
            printf("A cold wind blows...\n");
            break;
    }

    int random_spirit = rand() % 2;
    switch (random_spirit)
    {
        case 0:
            printf("A ghostly figure moves past you...\n");
            break;
        case 1:
            printf("You feel a cold hand brush against your skin...\n");
            break;
    }
}

int main()
{
    haunted_house();
    return 0;
}