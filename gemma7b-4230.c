//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, health = 100, inventory[] = {0, 0, 0}, monster_health = 50;

    printf("You wake up in a dark, cold room. The only sound is your breathing and the ticking clock.\n");
    printf("Suddenly, a monster appears! Prepare for battle!\n");

    while (health > 0 && monster_health > 0)
    {
        printf("What do you want to do? (1) Attack, (2) Defend, (3) Use Item\n");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                inventory[0] = inventory[0] - 1;
                monster_health = monster_health - inventory[0] * 2;
                printf("You attack the monster, dealing %d damage.\n", inventory[0] * 2);
                break;
            case 2:
                inventory[1] = inventory[1] - 1;
                printf("You defend against the monster's attack, blocking %d damage.\n", inventory[1]);
                break;
            case 3:
                if (inventory[2] > 0)
                {
                    inventory[2] = inventory[2] - 1;
                    printf("You use an item on the monster, dealing %d damage.\n", inventory[2] * 2);
                    monster_health = monster_health - inventory[2] * 2;
                }
                else
                {
                    printf("You have no items to use.\n");
                }
                break;
            default:
                printf("Invalid input.\n");
        }

        if (monster_health <= 0)
        {
            printf("You have defeated the monster! You win!\n");
            exit(0);
        }
        else if (health <= 0)
        {
            printf("You have run out of health. Game over.\n");
            exit(0);
        }
    }

    return 0;
}