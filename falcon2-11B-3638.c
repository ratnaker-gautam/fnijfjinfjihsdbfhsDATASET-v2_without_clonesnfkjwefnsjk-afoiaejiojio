//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 100
#define ROWS 20
#define COLUMNS 5
#define CELL_SIZE 5
#define CELL_COLOR '#'
#define LIVE_CELL_COLOR 'O'
#define DEAD_CELL_COLOR '.'

int main() {
    srand(time(0));

    int board[BOARD_SIZE][BOARD_SIZE];
    int next_board[BOARD_SIZE][BOARD_SIZE];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == 0 || i == BOARD_SIZE - 1 || j == 0 || j == BOARD_SIZE - 1) {
                next_board[i][j] = board[i][j];
            } else {
                int neighbors = 0;
                neighbors += (board[i - 1][j - 1] == 1? 1 : 0);
                neighbors += (board[i - 1][j] == 1? 1 : 0);
                neighbors += (board[i - 1][j + 1] == 1? 1 : 0);
                neighbors += (board[i][j - 1] == 1? 1 : 0);
                neighbors += (board[i][j + 1] == 1? 1 : 0);
                neighbors += (board[i + 1][j - 1] == 1? 1 : 0);
                neighbors += (board[i + 1][j] == 1? 1 : 0);
                neighbors += (board[i + 1][j + 1] == 1? 1 : 0);

                if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                    next_board[i][j] = 0;
                } else if (board[i][j] == 0 && neighbors == 3) {
                    next_board[i][j] = 1;
                }
            }
        }
    }

    printf("Previous Board: \n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            printf("%c ", CELL_COLOR);
        }
        printf("\n");
    }

    printf("\n\nNext Board: \n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            printf("%c ", CELL_COLOR);
        }
        printf("\n");
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (next_board[i][j] == 1) {
                printf("%c ", LIVE_CELL_COLOR);
            } else {
                printf("%c ", DEAD_CELL_COLOR);
            }
        }
        printf("\n");
    }

    return 0;
}