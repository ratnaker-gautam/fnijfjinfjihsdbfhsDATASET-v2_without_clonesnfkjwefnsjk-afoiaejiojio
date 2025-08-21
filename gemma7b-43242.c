//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10

typedef struct Enemy {
    char name[20];
    int health;
    int strength;
    int location[2];
} Enemy;

Enemy enemies[MAX_ENEMIES];

void initEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].health = rand() % 100 + 1;
        enemies[i].strength = rand() % 5 + 1;
        enemies[i].location[0] = rand() % 10 + 1;
        enemies[i].location[1] = rand() % 10 + 1;
        strcpy(enemies[i].name, "Scavenger");
    }
}

void battle(Enemy* enemy) {
    printf("You encounter a %s at (%d, %d).\n", enemy->name, enemy->location[0], enemy->location[1]);
    printf("The enemy has %d health and %d strength.\n", enemy->health, enemy->strength);

    // Fight the enemy
    for (int i = 0; enemy->health > 0 && i < 10; i++) {
        int damage = rand() % enemy->strength + 1;
        enemy->health -= damage;
        printf("You dealt %d damage to the enemy.\n", damage);
    }

    if (enemy->health <= 0) {
        printf("You have defeated the enemy.\n");
    } else {
        printf("The enemy has retreated.\n");
    }
}

int main() {
    initEnemies();

    for (int i = 0; i < MAX_ENEMIES; i++) {
        battle(&enemies[i]);
    }

    return 0;
}