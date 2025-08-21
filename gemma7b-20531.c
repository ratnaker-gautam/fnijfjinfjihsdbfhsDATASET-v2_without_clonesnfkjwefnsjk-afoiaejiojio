//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t;
    srand(time(NULL));

    printf("Welcome to the Haunted House of Crazy Larry!\n");
    printf("Prepare to experience a nightmare...!\n");

    // Create a random number between 1 and 10 to determine the number of ghosts
    int numGhosts = rand() % 10 + 1;

    // Create a loop to simulate the ghosts
    for (int i = 0; i < numGhosts; i++)
    {
        // Generate a random sound effect
        int soundEffect = rand() % 5;

        // Play the sound effect
        switch (soundEffect)
        {
            case 0:
                printf("Boo hoo hoo!\n");
                break;
            case 1:
                printf("Screecch!\n");
                break;
            case 2:
                printf("Whispering...\n");
                break;
            case 3:
                printf("Coughing...\n");
                break;
            case 4:
                printf("Clicking...\n");
                break;
        }

        // Simulate the ghost's movement
        int direction = rand() % 4;

        // Move the ghost in the direction
        switch (direction)
        {
            case 0:
                printf("The ghost moves north.\n");
                break;
            case 1:
                printf("The ghost moves south.\n");
                break;
            case 2:
                printf("The ghost moves east.\n");
                break;
            case 3:
                printf("The ghost moves west.\n");
                break;
        }

        // Pause for a random amount of time
        int pauseTime = rand() % 5 + 1;

        // Pause the program
        sleep(pauseTime);
    }

    // End the program
    return 0;
}