//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice;
    char name[20];
    int health = 100;
    char location = 'A';

    printf("Welcome to the Text-Based Adventure Game, %s!", name);

    while (health > 0)
    {
        printf("\nYou are currently at location %c.", location);

        printf("\nWhat would you like to do? (1) Attack, (2) Defend, (3) Search, (4) Use Item");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("You attacked the enemy. You dealt %d damage.", rand() % 10);
                break;
            case 2:
                printf("You defended against the enemy. You took no damage.");
                break;
            case 3:
                printf("You searched the area. You found a weapon.");
                break;
            case 4:
                printf("You used an item. You healed yourself.");
                break;
            default:
                printf("Invalid input.");
                break;
        }

        if (location == 'A')
        {
            // Fight the enemy
            health -= rand() % 5;
            printf("The enemy attacked you. You took %d damage.", health - 100);
            if (health <= 0)
            {
                printf("You have died. Game Over!");
                break;
            }
        }
        else if (location == 'B')
        {
            // Solve the puzzle
            printf("You solved the puzzle. You won!");
            break;
        }
        else
        {
            // Move to the next location
            location = 'B';
        }
    }

    return 0;
}