//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50

int board[ROWS][COLS];

void init() {
    srand(time(NULL));
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    printf("Initial board created with %d live cells.\n", count);
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbours = 0;
            if (i > 0 && board[i-1][j] == 1) {
                live_neighbours++;
            }
            if (i < ROWS-1 && board[i+1][j] == 1) {
                live_neighbours++;
            }
            if (j > 0 && board[i][j-1] == 1) {
                live_neighbours++;
            }
            if (j < COLS-1 && board[i][j+1] == 1) {
                live_neighbours++;
            }
            if (live_neighbours == 3) {
                new_board[i][j] = 1;
            } else if (live_neighbours == 2 && board[i][j] == 1) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init();
    while (1) {
        print_board();
        next_generation();
        printf("\nPress enter to continue...");
        getchar();
    }
    return 0;
}