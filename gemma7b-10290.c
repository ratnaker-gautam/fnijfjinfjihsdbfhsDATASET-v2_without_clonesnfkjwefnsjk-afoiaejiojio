//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice;
    char name[20];
    int health = 100;
    int strength = 15;
    char location = 'A';

    printf("Welcome to the pixelated world of Text-Based Adventure!\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    while (health > 0)
    {
        system("CLS");
        printf("You are in location %c.\n", location);
        printf("What would you like to do? (1) Attack, (2) Search, (3) Defend\n");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("You attacked the enemy. You dealt %d damage.\n", strength);
                break;
            case 2:
                printf("You searched for treasures. You found a gold coin.\n");
                break;
            case 3:
                printf("You defended against an enemy attack. You took no damage.\n");
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Combat system
        if (choice == 1)
        {
            int enemyHealth = 50;
            while (enemyHealth > 0 && health > 0)
            {
                printf("The enemy attacked you. You took %d damage.\n", enemyHealth);
                strength = strength - enemyHealth;
                enemyHealth = enemyHealth - strength;
            }
        }

        if (health <= 0)
        {
            printf("Game over! You have perished.\n");
        }
    }

    return 0;
}