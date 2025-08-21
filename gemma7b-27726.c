//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    system("clear");
    srand(time(NULL));

    // Game variables
    int player_health = 100;
    int monster_health = 100;
    int player_damage = 15;
    int monster_damage = 20;

    // Game loop flag
    int is_playing = 1;

    // Main game loop
    while (is_playing)
    {
        // Display game information
        printf("Player Health: %d\n", player_health);
        printf("Monster Health: %d\n", monster_health);

        // Attack the monster
        printf("Enter 'a' to attack the monster: ");
        char attack_command = getchar();

        // Check if the player wants to attack
        if (attack_command == 'a')
        {
            // Calculate damage
            int damage = player_damage + rand() % 5;

            // Subtract damage from the monster's health
            monster_health -= damage;

            // Print the damage dealt
            printf("You dealt %d damage to the monster.\n", damage);
        }

        // Check if the monster is dead
        if (monster_health <= 0)
        {
            // Player wins
            printf("You have defeated the monster!\n");
            is_playing = 0;
        }

        // Check if the player is dead
        else if (player_health <= 0)
        {
            // Player loses
            printf("You have died. Game over.\n");
            is_playing = 0;
        }

        // Pause the game
        system("pause");
    }

    return 0;
}