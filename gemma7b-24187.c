//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ENEMIES 5
#define MAX_DISTANCE 10

typedef struct Enemy {
    int x, y;
    int health;
} Enemy;

Enemy enemies[NUM_ENEMIES];

void initializeEnemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % MAX_DISTANCE;
        enemies[i].y = rand() % MAX_DISTANCE;
        enemies[i].health = 100;
    }
}

void updateEnemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x += rand() % 3 - 1;
        enemies[i].y += rand() % 3 - 1;
    }
}

void attackEnemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].health > 0) {
            enemies[i].health -= rand() % 10;
        }
    }
}

int main() {
    initializeEnemies();
    updateEnemies();
    attackEnemies();

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].health > 0) {
            printf("Enemy %d is still alive with %d health.\n", i, enemies[i].health);
        } else {
            printf("Enemy %d has been defeated.\n", i);
        }
    }

    return 0;
}