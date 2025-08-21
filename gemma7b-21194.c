//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int i, j, k, choice;
    char name[20];

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Hello, %s, prepare for a terrifying experience...\n", name);

    // Create a spooky atmosphere
    srand(time(NULL));
    k = rand() % 3;
    switch (k)
    {
        case 0:
            printf("The wind howls through the trees, and a cold wind blows through your skin.\n");
            break;
        case 1:
            printf("A chilling melody echoes through the halls, and the hairs on your neck stand on end.\n");
            break;
        case 2:
            printf("The smell of decay and blood fills your nostrils, and your stomach lurches.\n");
            break;
    }

    // Choose your path
    printf("You find yourself in a dark and empty hallway. There are two doors before you.\n");
    printf("Door 1: It appears to be made of blood and oozes with a sinister glow.\n");
    printf("Door 2: It looks like a shimmering portal, emanating a feeling of dread and uncertainty.\n");

    printf("Please make a choice by entering the number of the door you want to open: ");
    scanf("%d", &choice);

    // The chosen door opens...
    switch (choice)
    {
        case 1:
            printf("You open the door and are greeted by a bloodstained figure who screams your name.\n");
            break;
        case 2:
            printf("You open the door and are engulfed in a blinding flash of light, and then...nothing.\n");
            break;
    }

    // The haunted house ends...
    printf("Thank you for playing the Haunted House Simulator, %s. We hope you enjoyed the experience!\n", name);

    return 0;
}