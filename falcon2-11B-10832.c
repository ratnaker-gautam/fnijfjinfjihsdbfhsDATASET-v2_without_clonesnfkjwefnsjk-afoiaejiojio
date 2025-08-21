//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];
int alive_count = 0;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2 == 0;
        }
    }
}

void display_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = 0;

            if (i > 0) {
                neighbors += board[i-1][j];
            }

            if (j > 0) {
                neighbors += board[i][j-1];
            }

            if (i < ROWS-1) {
                neighbors += board[i+1][j];
            }

            if (j < COLS-1) {
                neighbors += board[i][j+1];
            }

            if (board[i][j] == 0) {
                if (neighbors == 3) {
                    board[i][j] = 1;
                    alive_count++;
                }
            } else {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = 0;
                    alive_count--;
                }
            }
        }
    }
}

int main() {
    init_board();
    display_board();

    while (alive_count > 0) {
        update_board();
        display_board();
        printf("\n");
        sleep(1);
    }

    return 0;
}