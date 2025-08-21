//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char current_location[20] = "The Ruins of Old New York";
    char inventory[10] = "";
    int health = 100;
    int is_alive = 1;

    printf("Welcome to %s. You are a lone survivor in a post-apocalyptic world.", current_location);

    // Loop until the player chooses an option or dies
    while (is_alive)
    {
        printf("\nWhat do you want to do? (Inventory, Explore, Attack, Quit): ");
        char input[20];
        scanf("%s", input);

        // Check if the player wants to inventory
        if (strcmp(input, "Inventory") == 0)
        {
            printf("Your inventory: %s", inventory);
        }

        // Check if the player wants to explore
        else if (strcmp(input, "Explore") == 0)
        {
            printf("You explore your surroundings and find a hidden cache. You have added a weapon to your inventory.");
            inventory[0] = "Weapon";
        }

        // Check if the player wants to attack
        else if (strcmp(input, "Attack") == 0)
        {
            printf("You attack a group of raiders. You have successfully defeated them. You have gained supplies and experience.");
            inventory[0] = "Weapons";
            health++;
        }

        // Check if the player wants to quit
        else if (strcmp(input, "Quit") == 0)
        {
            printf("Thank you for playing. You have survived the apocalypse.");
            is_alive = 0;
        }

        // Check if the player's health has dropped to 0
        if (health <= 0)
        {
            printf("You have run out of health. Game over.");
            is_alive = 0;
        }
    }

    return 0;
}