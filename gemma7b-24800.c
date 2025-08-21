//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY 10

typedef struct Enemy {
    int x, y;
    char symbol;
    int health;
} Enemy;

Enemy enemies[MAX_ENEMY];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMY; i++) {
        enemies[i].x = rand() % 10;
        enemies[i].y = rand() % 10;
        enemies[i].symbol = 'o';
        enemies[i].health = 100;
    }
}

void drawEnemies() {
    for (int i = 0; i < MAX_ENEMY; i++) {
        printf("%c ", enemies[i].symbol);
    }
    printf("\n");
}

void moveEnemies() {
    for (int i = 0; i < MAX_ENEMY; i++) {
        int direction = rand() % 4;
        switch (direction) {
            case 0:
                enemies[i].x--;
                break;
            case 1:
                enemies[i].x++;
                break;
            case 2:
                enemies[i].y--;
                break;
            case 3:
                enemies[i].y++;
                break;
        }
    }
}

int main() {
    initializeEnemies();
    drawEnemies();
    moveEnemies();
    drawEnemies();
    return 0;
}