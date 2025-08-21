//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY_ROWS 5
#define MAX_ENEMY_COLS 10

typedef struct Enemy {
    int x;
    int y;
    int direction;
} Enemy;

Enemy enemies[MAX_ENEMY_ROWS][MAX_ENEMY_COLS];

void initializeEnemies() {
    for (int r = 0; r < MAX_ENEMY_ROWS; r++) {
        for (int c = 0; c < MAX_ENEMY_COLS; c++) {
            enemies[r][c].x = -1;
            enemies[r][c].y = -1;
            enemies[r][c].direction = 0;
        }
    }
}

void moveEnemies() {
    for (int r = 0; r < MAX_ENEMY_ROWS; r++) {
        for (int c = 0; c < MAX_ENEMY_COLS; c++) {
            switch (enemies[r][c].direction) {
                case 0:
                    enemies[r][c].x++;
                    break;
                case 1:
                    enemies[r][c].x--;
                    break;
                case 2:
                    enemies[r][c].y++;
                    break;
                case 3:
                    enemies[r][c].y--;
                    break;
            }

            if (enemies[r][c].x >= MAX_ENEMY_COLS - 1) {
                enemies[r][c].direction = 1;
            } else if (enemies[r][c].x <= 0) {
                enemies[r][c].direction = 0;
            }

            if (enemies[r][c].y >= MAX_ENEMY_ROWS - 1) {
                enemies[r][c].direction = 3;
            } else if (enemies[r][c].y <= 0) {
                enemies[r][c].direction = 2;
            }
        }
    }
}

int main() {
    initializeEnemies();

    // Game loop
    while (1) {
        moveEnemies();

        // Draw enemies
        for (int r = 0; r < MAX_ENEMY_ROWS; r++) {
            for (int c = 0; c < MAX_ENEMY_COLS; c++) {
                if (enemies[r][c].x != -1 && enemies[r][c].y != -1) {
                    printf("E");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Sleep
        sleep(1);
    }

    return 0;
}