//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main()
{
    time_t t;
    srand(time(NULL));

    // Create a haunted house
    int house[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Set the haunted house
    house[2] = 1;
    house[5] = 1;
    house[7] = 1;

    // Loop until the player escapes
    while (!house[9])
    {
        // Display the haunted house
        for (int i = 0; i < 10; i++)
        {
            printf("%c ", house[i] ? '#' : '.');
        }

        // Move the player
        int move = rand() % 4;

        // Move north
        if (move == 0)
            house[0] = 1;

        // Move south
        else if (move == 1)
            house[9] = 1;

        // Move east
        else if (move == 2)
            house[6] = 1;

        // Move west
        else if (move == 3)
            house[8] = 1;

        // Check if the player has escaped
        if (house[9] == 1)
            printf("You have escaped the haunted house!\n");
    }

    return 0;
}