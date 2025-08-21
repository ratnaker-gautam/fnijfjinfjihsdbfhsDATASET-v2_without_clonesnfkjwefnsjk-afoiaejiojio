//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void play_game()
{
    char character_name[20];
    int character_health = 100;
    int character_strength = 20;
    int character_intelligence = 15;
    int enemy_health = 50;
    int enemy_strength = 12;
    int enemy_intelligence = 8;

    printf("Welcome to the realm of legend, %s!\n", character_name);
    printf("You find yourself in a perilous dungeon, facing a menacing enemy.\n");

    // Battle sequence
    while (character_health > 0 && enemy_health > 0)
    {
        // Roll for attack
        int attack_roll = rand() % character_strength + 1;

        // Calculate damage
        int damage = attack_roll - enemy_intelligence;

        // Inflict damage on the enemy
        enemy_health -= damage;

        // Check if the enemy is dead
        if (enemy_health <= 0)
        {
            printf("You have slain the enemy!\n");
            break;
        }

        // Enemy's turn
        attack_roll = rand() % enemy_strength + 1;
        damage = attack_roll - character_intelligence;

        // Inflict damage on the character
        character_health -= damage;

        // Check if the character is dead
        if (character_health <= 0)
        {
            printf("You have perished in battle.\n");
            break;
        }

        // Display the status of the battle
        printf("Your health: %d\n", character_health);
        printf("Enemy's health: %d\n", enemy_health);
    }

    // Game over
    printf("Thank you for playing, %s. May your legend live on.\n", character_name);
}

int main()
{
    play_game();

    return 0;
}