//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY_COUNT 10

typedef struct Enemy {
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

Enemy enemies[MAX_ENEMY_COUNT];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        enemies[i].name[0] = '\0';
        enemies[i].health = 100;
        enemies[i].attack = rand() % 20 + 1;
        enemies[i].defense = rand() % 20 + 1;
    }
}

void battle() {
    int playerHealth = 100;
    int playerAttack = rand() % 20 + 1;
    int playerDefense = rand() % 20 + 1;

    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        if (enemies[i].health > 0) {
            int enemyAttack = enemies[i].attack;
            int enemyDefense = enemies[i].defense;

            int damageTaken = playerAttack - enemyDefense;
            enemies[i].health -= damageTaken;

            if (enemies[i].health <= 0) {
                printf("You defeated %s!\n", enemies[i].name);
            } else {
                printf("Enemy %s took %d damage.\n", enemies[i].name, damageTaken);
            }
        }
    }

    if (playerHealth <= 0) {
        printf("Game over! You have been defeated.\n");
    } else {
        printf("You have won! Congratulations!\n");
    }
}

int main() {
    initializeEnemies();
    battle();

    return 0;
}