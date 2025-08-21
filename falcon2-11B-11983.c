//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int board[8][8] = {
        { 1, 0, 1, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    int generation = 0;
    int i, j;

    while (1) {
        generation++;

        printf("\nGeneration %d:\n", generation);

        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                printf("%d", board[i][j]);
                if (j == 7) {
                    printf("\n");
                } else {
                    printf(" ");
                }
            }
        }

        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                if (board[i][j] == 1) {
                    if (i == 0 || i == 7 || j == 0 || j == 7) {
                        board[i][j] = 0;
                    } else {
                        int neighbors = 0;
                        neighbors += board[i - 1][j - 1] + board[i - 1][j] + board[i - 1][j + 1] +
                                 board[i][j - 1] + board[i][j + 1] + board[i + 1][j - 1] + board[i + 1][j] +
                                 board[i + 1][j + 1];

                        if (board[i][j] == 1 && neighbors == 2 || board[i][j] == 0 && neighbors == 3) {
                            board[i][j] = 1;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                } else {
                    board[i][j] = 0;
                }
            }
        }
    }
}