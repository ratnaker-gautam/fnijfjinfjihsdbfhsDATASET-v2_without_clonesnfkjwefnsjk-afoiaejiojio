//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    system("clear");
    srand(time(NULL));

    // Create a haunted house
    int house[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Place ghosts in the house
    house[rand() % 10] = 1;
    house[rand() % 10] = 1;
    house[rand() % 10] = 1;

    // Turn on the lights
    house[rand() % 10] = 2;

    // Open the front door
    printf("You hear a creak on the front door.\n");

    // Check if the door is open
    if (house[0] == 0)
    {
        printf("You open the door and step inside.\n");
    }
    else
    {
        printf("The door is already open. You hear a ghostly moan.\n");
    }

    // Explore the house
    for (int i = 0; i < 10; i++)
    {
        if (house[i] == 1)
        {
            printf("You see a ghost standing in the %dth room.\n", i + 1);
        }
        else if (house[i] == 2)
        {
            printf("You see a light shining in the %dth room.\n", i + 1);
        }
    }

    // Leave the house
    printf("You turn around and leave the haunted house.\n");

    return 0;
}