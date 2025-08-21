//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void haunt_house()
{
    // Create a spooky atmosphere
    srand(time(NULL));
    int rand_num = rand() % 3;

    // Choose a haunted item
    switch (rand_num)
    {
        case 0:
            printf("You hear a disembodied groan.\n");
            break;
        case 1:
            printf("A cold wind blows through the house, extinguishing your candle.\n");
            break;
        case 2:
            printf("A ghostly figure appears before you.\n");
            break;
    }

    // Simulate a haunting event
    int event_num = rand() % 5;

    // Create a haunting event
    switch (event_num)
    {
        case 0:
            printf("A door slams shut.\n");
            break;
        case 1:
            printf("A bloodcurdling scream echoes through the halls.\n");
            break;
        case 2:
            printf("A cold hand brushes against your skin.\n");
            break;
        case 3:
            printf("You hear footsteps behind you.\n");
            break;
        case 4:
            printf("A ghostly voice whispers in your ear.\n");
            break;
    }

    // Add a creepy sound effect
    printf("Click... click... click...\n");

    // Make the user feel scared
    printf("You are alone and terrified in a haunted house. What will you do? ");
}

int main()
{
    haunt_house();

    return 0;
}