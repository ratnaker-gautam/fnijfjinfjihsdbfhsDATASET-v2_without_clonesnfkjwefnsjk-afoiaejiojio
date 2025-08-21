//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int health = 100;
    int armor = 0;
    char inventory[10] = "";

    printf("You wake up in a dark and dingy apartment, the smell of cheap smoke and despair clinging to the air.\n");

    // Loop until the player decides to leave
    while (1)
    {
        // Display available options
        printf("What would you like to do? (look, move, attack, inventory): ");

        // Get the player's input
        char input[20];
        scanf("%s", input);

        // Check if the input is valid
        if (strcmp(input, "look") == 0 || strcmp(input, "move") == 0 || strcmp(input, "attack") == 0 || strcmp(input, "inventory") == 0)
        {
            // Execute the player's action
            switch (strcmp(input, "look"))
            {
                case 0:
                    printf("You see a rotting sofa, a broken television, and a pile of dirty laundry.\n");
                    break;
                case 1:
                    printf("You move towards the window, but it is boarded up. You hear a shuffling sound in the hallway.\n");
                    break;
                case 2:
                    printf("You grab a nearby pipe and attack the shuffling figure. It is a demon, and it is not pleased.\n");
                    health -= 20;
                    break;
                case 3:
                    printf("You open your inventory and see that you have a rusty knife and a few bandages.\n");
                    break;
            }
        }
        else
        {
            printf("Invalid input. Please try again.\n");
        }

        // Check if the player's health is below 0
        if (health <= 0)
        {
            printf("You are dead. Game over.\n");
            break;
        }
    }

    return 0;
}