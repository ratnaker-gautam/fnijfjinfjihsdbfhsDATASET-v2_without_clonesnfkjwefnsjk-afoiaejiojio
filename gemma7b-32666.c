//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENEMIES 10

typedef struct Enemy {
    int health;
    int position;
    char direction;
} Enemy;

Enemy enemies[MAX_ENEMIES];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].health = 100;
        enemies[i].position = rand() % 10;
        enemies[i].direction = 'A' + rand() % 4;
    }
}

void moveEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        switch (enemies[i].direction) {
            case 'A':
                enemies[i].position++;
                break;
            case 'D':
                enemies[i].position--;
                break;
            case 'U':
                enemies[i].position--;
                break;
            case 'S':
                enemies[i].position++;
                break;
        }
    }
}

int main() {
    initializeEnemies();
    moveEnemies();

    for (int i = 0; i < MAX_ENEMIES; i++) {
        printf("Enemy %d: Health: %d, Position: %d, Direction: %c\n", i, enemies[i].health, enemies[i].position, enemies[i].direction);
    }

    return 0;
}