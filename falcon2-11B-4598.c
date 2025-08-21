//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10
#define BOARD_MARGIN 2

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int liveCells = 0;

    printf("Welcome to the Game of Life!\n");

    for (int i = BOARD_MARGIN; i < BOARD_SIZE - BOARD_MARGIN; i++) {
        for (int j = BOARD_MARGIN; j < BOARD_SIZE - BOARD_MARGIN; j++) {
            board[i][j] = 0;
        }
    }

    board[4][4] = 1;
    board[5][4] = 1;
    board[4][5] = 1;
    board[5][5] = 1;
    board[4][6] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;
    board[7][5] = 1;
    board[8][4] = 1;

    printf("Initial board:\n");
    for (int i = BOARD_MARGIN; i < BOARD_SIZE - BOARD_MARGIN; i++) {
        for (int j = BOARD_MARGIN; j < BOARD_SIZE - BOARD_MARGIN; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("\n\n");

    for (int i = 0; i < BOARD_SIZE - BOARD_MARGIN; i++) {
        for (int j = 0; j < BOARD_SIZE - BOARD_MARGIN; j++) {
            int liveNeighbors = 0;

            if (i > 0) {
                if (board[i - 1][j]) {
                    liveNeighbors++;
                }
            }

            if (i < BOARD_SIZE - BOARD_MARGIN - 1) {
                if (board[i + 1][j]) {
                    liveNeighbors++;
                }
            }

            if (j > 0) {
                if (board[i][j - 1]) {
                    liveNeighbors++;
                }
            }

            if (j < BOARD_SIZE - BOARD_MARGIN - 1) {
                if (board[i][j + 1]) {
                    liveNeighbors++;
                }
            }

            if (board[i][j]) {
                if (liveNeighbors == 2 || liveNeighbors == 3) {
                    board[i][j] = 1;
                } else if (liveNeighbors == 3) {
                    board[i][j] = 1;
                    liveCells++;
                }
            } else if (liveNeighbors == 3) {
                board[i][j] = 1;
                liveCells++;
            }
        }
    }

    printf("\n\n");

    for (int i = BOARD_MARGIN; i < BOARD_SIZE - BOARD_MARGIN; i++) {
        for (int j = BOARD_MARGIN; j < BOARD_SIZE - BOARD_MARGIN; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("\nTotal number of live cells: %d\n", liveCells);

    return 0;
}