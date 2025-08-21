//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a loop to simulate the haunted house experience
    for (int i = 0; i < 10; i++)
    {
        // Get the user's input
        printf("Enter a command: ");
        char command[20];
        scanf("%s", command);

        // Check if the user wants to explore the house
        if (strcmp(command, "explore") == 0)
        {
            // Simulate exploring the house
            printf("You explore the haunted house. You hear footsteps behind you and feel a cold wind blowing through your hair.\n");

            // Generate a random event
            int event = rand() % 3;

            // Check if the event is a ghostly apparition
            if (event == 0)
            {
                printf("You see a ghostly apparition. It whispers your name and then disappears.\n");
            }
            // Check if the event is a disembodied hand
            else if (event == 1)
            {
                printf("You feel a disembodied hand brush against your skin. You hear a scream and then silence.\n");
            }
            // Check if the event is a blood stain
            else if (event == 2)
            {
                printf("You see a blood stain on the floor. It appears to be fresh and dripping.\n");
            }
        }
        // Check if the user wants to leave the house
        else if (strcmp(command, "leave") == 0)
        {
            // Simulate leaving the house
            printf("You leave the haunted house. You feel safe and relieved.\n");
        }
        // Check if the user wants to quit
        else if (strcmp(command, "quit") == 0)
        {
            // Quit the game
            printf("Thank you for playing. Goodbye.\n");
            exit(0);
        }
        else
        {
            // Invalid command
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}