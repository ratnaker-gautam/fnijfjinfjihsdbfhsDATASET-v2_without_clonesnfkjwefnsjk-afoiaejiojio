//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define NEIGHBOURS 8

typedef struct Cell {
    int x, y;
    int age;
    int alive;
} Cell;

void init(Cell board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
            board[i][j].age = 0;
            board[i][j].alive = rand() % 2;
        }
    }
}

void print(Cell board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].alive) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void nextGeneration(Cell board[][COLS]) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int aliveNeighbours = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = i + k;
                    int y = j + l;
                    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
                        if (board[x][y].alive) {
                            aliveNeighbours++;
                        }
                    }
                }
            }
            if (board[i][j].alive && (aliveNeighbours < 2 || aliveNeighbours > 3)) {
                board[i][j].alive = 0;
            } else if (!board[i][j].alive && aliveNeighbours == 3) {
                board[i][j].alive = 1;
            }
            board[i][j].age++;
        }
    }
}

int main() {
    srand(time(NULL));
    Cell board[ROWS][COLS];
    init(board);
    while (1) {
        system("clear");
        print(board);
        nextGeneration(board);
        usleep(100000);
    }
    return 0;
}