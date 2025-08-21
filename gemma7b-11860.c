//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 5

typedef struct Enemy {
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

Enemy enemies[MAX_ENEMIES] = {
    {"Space Pirate", 100, 20, 15},
    {"Cosmic Terror", 80, 18, 12},
    {"Alien Overlord", 60, 16, 8},
    {"Planetary Destroyer", 40, 14, 5},
    {"Cosmic Horror", 20, 12, 2}
};

int main() {
    int playerHealth = 100;
    int playerAttack = 15;
    int playerDefense = 10;
    int enemyIndex = 0;

    srand(time(NULL));

    // Loop until the player's health is 0 or they defeat all enemies
    while (playerHealth > 0 && enemies[enemyIndex].health > 0) {
        // Display the enemy's name, health, and attack
        printf("Enemy: %s\n", enemies[enemyIndex].name);
        printf("Health: %d\n", enemies[enemyIndex].health);
        printf("Attack: %d\n", enemies[enemyIndex].attack);

        // Attack the enemy
        int damage = playerAttack - enemies[enemyIndex].defense;
        enemies[enemyIndex].health -= damage;

        // Check if the enemy is dead
        if (enemies[enemyIndex].health <= 0) {
            // Celebrate the victory
            printf("You have defeated %s!\n", enemies[enemyIndex].name);
            enemyIndex++;

            // If all enemies are defeated, the player wins
            if (enemyIndex == MAX_ENEMIES - 1) {
                printf("You have won the battle!\n");
            }
        } else {
            // Take damage from the enemy
            damage = enemies[enemyIndex].attack - playerDefense;
            playerHealth -= damage;

            // Display the player's health
            printf("Your health: %d\n", playerHealth);
        }
    }

    // The player has either won or lost
    if (playerHealth <= 0) {
        printf("You have lost the battle.\n");
    } else {
        printf("You have won the battle.\n");
    }

    return 0;
}