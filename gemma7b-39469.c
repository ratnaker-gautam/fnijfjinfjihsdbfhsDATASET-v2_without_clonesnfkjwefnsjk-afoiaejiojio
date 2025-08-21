//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENEMY_COUNT 5
#define PLAYER_HEALTH 100

typedef struct Enemy {
    int x;
    int y;
    char direction;
} Enemy;

Enemy enemies[MAX_ENEMY_COUNT];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        enemies[i].x = rand() % 10;
        enemies[i].y = rand() % 10;
        enemies[i].direction = 'a' + rand() % 4;
    }
}

void moveEnemies() {
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        switch (enemies[i].direction) {
            case 'a':
                enemies[i].x--;
                break;
            case 'd':
                enemies[i].x++;
                break;
            case 'w':
                enemies[i].y--;
                break;
            case 's':
                enemies[i].y++;
                break;
        }
    }
}

int main() {
    initializeEnemies();
    moveEnemies();

    printf("Enemies' positions:");
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        printf(" (%d, %d)", enemies[i].x, enemies[i].y);
    }

    return 0;
}