//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("#################################################\n");
    printf("## ENTER THE CYBERSPACE VOID, DETECTIVE...\n");
    printf("#################################################\n\n");

    // Define variables
    int health = 100;
    int ammo = 50;
    char weapon = 'a';

    // Game Loop
    while (health > 0)
    {
        // Display inventory
        printf("**Health:** %d/%d\n", health, health);
        printf("**Ammunition:** %d/%d\n", ammo, ammo);
        printf("**Weapon:** %c\n", weapon);

        // Choose an action
        printf("\nWhat do you want to do? (A) Attack, (R) Reload, (S) Search\n");
        char action = getchar();

        // Process action
        switch (action)
        {
            case 'a':
                // Attack
                printf("You attacked the enemy.\n");
                break;
            case 'r':
                // Reload
                printf("You reloaded your weapon.\n");
                break;
            case 's':
                // Search
                printf("You searched the area for clues.\n");
                break;
            default:
                // Invalid input
                printf("Invalid input.\n");
                break;
        }

        // Check for enemy health
        if (health <= 0)
        {
            printf("You have defeated the enemy.\n");
            break;
        }

        // Take damage
        health -= 10;

        // Check for ammo depletion
        if (ammo <= 0)
        {
            printf("You are out of ammo. You must reload.\n");
             ammo = 0;
        }
    }

    // Game Over
    printf("#################################################\n");
    printf("## GAME OVER\n");
    printf("#################################################\n");
}