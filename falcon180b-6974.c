//Falcon-180B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 80

struct alien {
    int row;
    int col;
    int alive;
};

struct alien aliens[ROW][COL];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            aliens[i][j].row = i;
            aliens[i][j].col = j;
            aliens[i][j].alive = 0;
        }
    }
}

void draw() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (aliens[i][j].alive == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (aliens[i][j].alive == 1) {
                aliens[i][j].row--;
                if (aliens[i][j].row < 0) {
                    aliens[i][j].row = ROW - 1;
                }
            }
        }
    }
}

void shoot(int row, int col) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            if (aliens[i][j].row == row && aliens[i][j].col == col) {
                aliens[i][j].alive = 0;
            }
        }
    }
}

int main() {
    int row, col, i, j;
    init();
    while (1) {
        system("clear");
        draw();
        printf("Enter row and column to shoot: ");
        scanf("%d %d", &row, &col);
        shoot(row, col);
        move();
        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (aliens[i][j].row == ROW - 1 && aliens[i][j].col == col) {
                    gameover();
                }
            }
        }
    }
    return 0;
}

void gameover() {
    printf("Game over!\n");
    exit(0);
}