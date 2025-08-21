//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SIZE 9
#define EMPTY 0
#define BOX_SIZE 3

int main() {

    srand(time(NULL));

    int board[MAX_SIZE][MAX_SIZE]; // the Sudoku board
    int box[3][3]; // a box in the board
    int i, j, k, x, y, n, count = 0;
    bool valid = false;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    while (!valid) {
        valid = true;
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    valid = false;
                    break;
                }
            }
            if (!valid) {
                break;
            }
        }
        if (valid) {
            break;
        }
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                board[i][j] = EMPTY;
            }
        }
    }

    printf("Sudoku board:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}