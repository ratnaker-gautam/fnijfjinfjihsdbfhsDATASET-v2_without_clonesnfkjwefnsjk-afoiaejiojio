//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENEMY 10
#define MAX_HEALTH 100

typedef struct Enemy {
    int health;
    char name[20];
} Enemy;

Enemy enemies[MAX_ENEMY];

int main() {
    int player_health = MAX_HEALTH;
    int enemy_index = 0;

    // Create enemies
    for (int i = 0; i < MAX_ENEMY; i++) {
        enemies[i].health = MAX_HEALTH;
        sprintf(enemies[i].name, "Enemy %d", i + 1);
    }

    // Engage in battle
    while (player_health > 0 && enemy_index < MAX_ENEMY) {
        // Attack the enemy
        enemies[enemy_index].health -= 20;

        // Check if the enemy is dead
        if (enemies[enemy_index].health <= 0) {
            printf("You have defeated %s.\n", enemies[enemy_index].name);
            enemy_index++;
        } else {
            // Take damage from the enemy
            player_health -= 10;

            // Display the player's health
            printf("Your health: %d\n", player_health);
        }
    }

    // Game over
    if (player_health <= 0) {
        printf("Game over. You have perished.\n");
    } else {
        printf("You have won! Congratulations!\n");
    }

    return 0;
}