//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice;
    char name[20];
    int health = 100;
    int strength = 15;
    int gold = 50;
    int inventory[5] = {0, 0, 0, 0, 0};

    printf("Welcome to the fantastical land of Aethelgard.\n");
    printf("Please choose a name: ");
    scanf("%s", name);

    printf("Greetings, %s. You have a journey ahead of you.\n", name);

    // Main game loop
    while (health > 0)
    {
        // Display options
        printf("\nWhat would you like to do?\n");
        printf("1. Travel\n");
        printf("2. Attack\n");
        printf("3. Inventory\n");
        printf("4. Rest\n");

        // Get user input
        scanf("%d", &choice);

        // Process user input
        switch (choice)
        {
            case 1:
                // Travel code
                break;
            case 2:
                // Attack code
                break;
            case 3:
                // Inventory code
                break;
            case 4:
                // Rest code
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    // Game over
    printf("Your journey ends here, %s. Thank you for playing.\n", name);
    printf("Your final gold: %d\n", gold);
    printf("Your inventory: ");
    for (int i = 0; i < 5; i++)
    {
        if (inventory[i] > 0)
        {
            printf("%d ", inventory[i]);
        }
    }
    printf("\n");

    return 0;
}