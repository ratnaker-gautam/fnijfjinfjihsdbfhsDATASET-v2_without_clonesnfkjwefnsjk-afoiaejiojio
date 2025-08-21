//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 5

typedef struct Enemy {
    char name[20];
    int health;
    int attack;
} Enemy;

Enemy enemies[MAX_ENEMIES] = {
    {"Goblin", 100, 15},
    {"skeleton", 150, 20},
    {"troll", 200, 25},
    {"Ogre", 250, 30},
    {"Dragon", 300, 35}
};

int main() {
    srand(time(NULL));

    int player_health = 100;
    int player_attack = 10;

    int enemies_left = MAX_ENEMIES;

    while (player_health > 0 && enemies_left > 0) {
        // Randomly select an enemy
        int enemy_index = rand() % MAX_ENEMIES;

        // Attack the enemy
        int damage = player_attack - enemies[enemy_index].attack;

        // Enemy takes damage
        enemies[enemy_index].health -= damage;

        // Check if the enemy is dead
        if (enemies[enemy_index].health <= 0) {
            // Enemy is dead, remove it from the battlefield
            enemies_left--;
        }

        // Print the enemy's health
        printf("Enemy health: %d\n", enemies[enemy_index].health);

        // Check if the player is dead
        if (player_health <= 0) {
            // Game over, you are dead
            printf("Game over! You are dead.\n");
            break;
        }
    }

    // You survived, congratulations!
    printf("Congratulations! You survived!\n");

    return 0;
}