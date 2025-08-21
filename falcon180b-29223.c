//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define ALIVE 1
#define DEAD 0

int main() {
    srand(time(NULL));
    int rows = rand() % MAX_ROWS + 1;
    int cols = rand() % MAX_COLS + 1;
    bool board[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = rand() % 2 == 0? ALIVE : DEAD;
        }
    }
    while (true) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int aliveNeighbors = 0;
                if (board[i][j] == ALIVE) {
                    for (int k = -1; k <= 1; k++) {
                        for (int l = -1; l <= 1; l++) {
                            if (k == 0 && l == 0)
                                continue;
                            if (i + k >= 0 && i + k < rows && j + l >= 0 && j + l < cols) {
                                aliveNeighbors += board[i + k][j + l];
                            }
                        }
                    }
                }
                if (aliveNeighbors == 2 || aliveNeighbors == 3) {
                    board[i][j] = ALIVE;
                } else if (aliveNeighbors > 3) {
                    board[i][j] = DEAD;
                } else if (aliveNeighbors < 2) {
                    board[i][j] = DEAD;
                }
            }
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == ALIVE) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}