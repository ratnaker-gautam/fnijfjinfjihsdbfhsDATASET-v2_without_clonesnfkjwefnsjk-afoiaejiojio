//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    char house[100] = "The Coldest House on the Left Side of the River";

    printf("Welcome to %s. Prepare for a terrifying experience...\n", house);

    // Ghosts of the past...
    int ghosts = rand() % 3;

    switch (ghosts)
    {
        case 0:
            printf("You sense a faint whiff of lavender and despair...\n");
            break;
        case 1:
            printf("The hairs on your neck prickle as a cold wind whispers secrets in your ear...\n");
            break;
        case 2:
            printf("A disembodied scream echoes through the halls... Can you hear it?\n");
            break;
    }

    // Creaking floorboards...
    int floorboards = rand() % 2;

    switch (floorboards)
    {
        case 0:
            printf("A single floorboard creaks open and shut, as if begging you to leave...\n");
            break;
        case 1:
            printf("The floorboards roar with a symphony of groans and scrapes, creating a terrifying melody...\n");
            break;
    }

    // Shadows dance...
    int shadows = rand() % 2;

    switch (shadows)
    {
        case 0:
            printf("The shadows dance and flicker, casting menacing shapes upon the walls...\n");
            break;
        case 1:
            printf("The shadows creep and crawl, as if they are alive and waiting to pounce...\n");
            break;
    }

    // You hear your own heartbeat...
    printf("You hear your own heartbeat quicken, as a sense of dread fills your chest...\n");

    // Prepare for the jump scare...
    sleep(rand() % 3);

    // BOOM! The lights go out and your scream echoes through the halls...
    printf("Suddenly, the lights flicker and go out, and a cold wind whips through the house...\n");
    printf("A terrifying scream escapes your throat as you jump out of bed...\n");

    return 0;
}