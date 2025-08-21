//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROWS 50
#define MAX_COLS 50

void init_board(int board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[MAX_ROWS][MAX_COLS]) {
    int i, j, count;
    int new_board[MAX_ROWS][MAX_COLS];

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            count = 0;
            if (i > 0 && board[i-1][j] == 1) count++;
            if (i < MAX_ROWS-1 && board[i+1][j] == 1) count++;
            if (j > 0 && board[i][j-1] == 1) count++;
            if (j < MAX_COLS-1 && board[i][j+1] == 1) count++;

            if (board[i][j] == 1 && (count == 2 || count == 3)) {
                new_board[i][j] = 1;
            } else if (board[i][j] == 0 && count == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main(int argc, char *argv[]) {
    int board[MAX_ROWS][MAX_COLS];
    int i, j;

    srand(time(NULL));
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}