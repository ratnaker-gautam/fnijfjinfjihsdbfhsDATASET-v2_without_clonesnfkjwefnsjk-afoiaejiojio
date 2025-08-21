//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    system("clear");

    // Game Variables
    int health = 100;
    int enemyHealth = 100;
    char character = 'A';
    char enemyCharacter = 'B';

    // Game Loop
    while (health > 0 && enemyHealth > 0)
    {
        // Display Game Status
        printf("-----------------------\n");
        printf("Health: %d\n", health);
        printf("Enemy Health: %d\n", enemyHealth);
        printf("Character: %c\n", character);
        printf("Enemy Character: %c\n", enemyCharacter);

        // Get User Input
        char input = getchar();

        // Process User Input
        switch (input)
        {
            case 'w':
                character = 'W';
                break;
            case 'a':
                character = 'A';
                break;
            case 's':
                character = 'S';
                break;
            case 'd':
                character = 'D';
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Attack Enemy
        if (character == 'W' || character == 'A' || character == 'S' || character == 'D')
        {
            enemyHealth -= 10;
            printf("You attacked the enemy.\n");
        }

        // Move Character
        switch (character)
        {
            case 'W':
                printf("You moved forward.\n");
                break;
            case 'A':
                printf("You moved left.\n");
                break;
            case 'S':
                printf("You moved back.\n");
                break;
            case 'D':
                printf("You moved right.\n");
                break;
        }

        // Check if Enemy is Dead
        if (enemyHealth <= 0)
        {
            printf("You defeated the enemy!\n");
            health = 0;
        }

        // Check if Player is Dead
        if (health <= 0)
        {
            printf("You are dead. Game over.\n");
            enemyHealth = 0;
        }
    }

    return 0;
}