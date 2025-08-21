//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

void main()
{
    system("clear");
    srand(time(NULL));

    int r = rand() % 3;
    switch (r)
    {
        case 0:
            system("play sound/scream1.wav");
            printf("You hear a scream in the hallway.\n");
            break;
        case 1:
            system("play sound/footstep.wav");
            printf("You hear footsteps in the hallway.\n");
            break;
        case 2:
            system("play sound/doorbell.wav");
            printf("You hear a doorbell ring.\n");
            break;
    }

    r = rand() % 2;
    switch (r)
    {
        case 0:
            printf("The door to the next room swings open.\n");
            break;
        case 1:
            printf("The wind blows through the curtains.\n");
            break;
    }

    r = rand() % 3;
    switch (r)
    {
        case 0:
            printf("A cold wind blows through the halls.\n");
            break;
        case 1:
            printf("The smell of blood and decay fills the air.\n");
            break;
        case 2:
            printf("You hear the sound of your own breathing.\n");
            break;
    }

    system("pause");
}