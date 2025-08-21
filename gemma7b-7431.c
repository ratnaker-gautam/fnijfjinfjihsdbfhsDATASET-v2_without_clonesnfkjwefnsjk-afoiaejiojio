//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Temple of Doom!\n");
    printf("------------------------\n");

    int hero_health = 100;
    int monster_health = 100;

    while (hero_health > 0 && monster_health > 0)
    {
        // Hero's turn
        printf("Enter your command: ");
        char command = getchar();

        switch (command)
        {
            case 'a':
                printf("You attacked the monster.\n");
                monster_health -= 10;
                break;
            case 'h':
                printf("You healed yourself.\n");
                hero_health += 10;
                break;
            case 'f':
                printf("You fled.\n");
                system("clear");
                return;
            default:
                printf("Invalid command.\n");
                break;
        }

        // Monster's turn
        if (monster_health > 0)
        {
            printf("The monster attacked you.\n");
            hero_health -= 15;
        }

        // Display the status of the battle
        printf("Hero's health: %d\n", hero_health);
        printf("Monster's health: %d\n", monster_health);
    }

    // The hero won or the monster won
    if (hero_health <= 0)
    {
        printf("You have been defeated. Game over!\n");
    }
    else
    {
        printf("You have slain the monster. You are a hero!\n");
    }

    return;
}