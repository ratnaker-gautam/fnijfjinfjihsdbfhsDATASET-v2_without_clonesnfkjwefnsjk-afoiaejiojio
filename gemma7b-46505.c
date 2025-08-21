//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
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

void battle(Enemy *enemy) {
    printf("You are battling %s!\n", enemy->name);
    printf("Their health is at %d.\n", enemy->health);

    // Attack and defend phases
    for (int i = 0; i < 3; i++) {
        int damage = rand() % enemy->attack + 1;
        enemy->health -= damage;

        if (enemy->health > 0) {
            printf("You deal %d damage to %s.\n", damage, enemy->name);
        } else {
            printf("You have defeated %s!\n", enemy->name);
            break;
        }

        int defense_roll = rand() % enemy->defense + 1;
        if (defense_roll > 5) {
            printf("Enemy block your attack.\n");
        } else {
            printf("Enemy takes damage.\n");
        }
    }

    if (enemy->health <= 0) {
        printf("You have won the battle!\n");
    } else {
        printf("You have lost the battle.\n");
    }
}

int main() {
    // Create an array of enemies
    Enemy enemies[MAX_ENEMIES];

    // Initialize the enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].name[0] = 'A' + i;
        enemies[i].health = 100 + i * 10;
        enemies[i].attack = 15 + i;
        enemies[i].defense = 8 + i;
    }

    // Choose an enemy to battle
    int enemy_index = rand() % MAX_ENEMIES;
    battle(&enemies[enemy_index]);

    return 0;
}