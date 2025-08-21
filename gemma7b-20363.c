//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int player_health = 100;
    int enemy_health = 50;
    char command;

    printf("You are a knight named Sir Alex in the medieval land of Azaria.\n");
    printf("You are currently fighting a goblin named Gruel.\n");
    printf("Your health: %d\n", player_health);
    printf("Enemy's health: %d\n", enemy_health);

    while (player_health > 0 && enemy_health > 0)
    {
        printf("Please enter a command: ");
        scanf("%c", &command);

        switch (command)
        {
            case 'a':
                // Attack
                enemy_health -= 10;
                printf("You attacked Gruel and dealt 10 damage.\n");
                break;
            case 'f':
                // Feast
                player_health += 15;
                printf("You feasted on a hearty meal and regained 15 health.\n");
                break;
            case 'h':
                // Heal
                player_health += 20;
                printf("You healed yourself and regained 20 health.\n");
                break;
            default:
                printf("Invalid command.\n");
                break;
        }

        printf("Your health: %d\n", player_health);
        printf("Enemy's health: %d\n", enemy_health);
    }

    if (player_health <= 0)
    {
        printf("You have been defeated by Gruel. Game Over.\n");
    }
    else
    {
        printf("You have defeated Gruel. You are a hero of Azaria.\n");
    }

    return 0;
}