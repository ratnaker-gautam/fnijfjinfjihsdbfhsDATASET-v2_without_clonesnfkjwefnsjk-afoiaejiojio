//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int rows = 30;
    int cols = 30;
    int cell_size = 10;
    int i, j;
    int board[rows][cols];

    srand(time(NULL));

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            board[i][j] = rand() % 2;
        }
    }

    printf("Initial Game Board:\n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (board[i][j] == 1) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (;;) {
        printf("\nGeneration %d:\n", 1);
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                int neighbors = 0;

                if (i > 0 && board[i - 1][j] == 1) {
                    neighbors++;
                }
                if (i < rows - 1 && board[i + 1][j] == 1) {
                    neighbors++;
                }
                if (j > 0 && board[i][j - 1] == 1) {
                    neighbors++;
                }
                if (j < cols - 1 && board[i][j + 1] == 1) {
                    neighbors++;
                }

                if (board[i][j] == 1) {
                    if (neighbors < 2 || neighbors > 3) {
                        board[i][j] = 0;
                    }
                } else {
                    if (neighbors == 3) {
                        board[i][j] = 1;
                    }
                }
            }
            printf("\n");
        }

        printf("\n");
    }

    return 0;
}