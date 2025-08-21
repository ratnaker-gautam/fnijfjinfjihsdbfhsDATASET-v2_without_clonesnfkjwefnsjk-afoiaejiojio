//Falcon-180B DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 21
#define COLS 80
#define BOARD_SIZE (ROWS * COLS)

#define BOARD_COLOR "\033[1;37m"
#define RESET_COLOR "\033[0m"

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int direction;
    int speed;
} Enemy;

void drawBoard(void) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        printf(BOARD_COLOR);
        for (j = 0; j < COLS; j++) {
            printf(" ");
        }
        printf(RESET_COLOR);
    }
}

void drawEnemies(Enemy enemies[], int numEnemies) {
    int i;
    for (i = 0; i < numEnemies; i++) {
        printf(BOARD_COLOR);
        printf("X");
        printf(RESET_COLOR);
    }
}

void moveEnemies(Enemy enemies[], int numEnemies) {
    int i;
    for (i = 0; i < numEnemies; i++) {
        if (enemies[i].position.y + enemies[i].speed < ROWS) {
            enemies[i].position.y += enemies[i].speed;
        } else {
            enemies[i].direction = -1;
        }
    }
}

int main() {
    srand(time(NULL));
    Enemy enemies[20];
    int numEnemies = 0;

    drawBoard();

    while (1) {
        moveEnemies(enemies, numEnemies);
        drawEnemies(enemies, numEnemies);
        printf("\n");
        usleep(100000);
        if (numEnemies < 20) {
            int x = rand() % COLS;
            int y = ROWS - 1;
            enemies[numEnemies].position.x = x;
            enemies[numEnemies].position.y = y;
            enemies[numEnemies].direction = 1;
            enemies[numEnemies].speed = rand() % 3 + 1;
            numEnemies++;
        }
    }

    return 0;
}