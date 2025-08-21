//Falcon-180B DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define MAX_ATTEMPTS 10

char board[ROWS][COLS] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

void generate_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void solve_board() {
    int i, j, k, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                for (k = 1; k <= MAX_ATTEMPTS; k++) {
                    if (is_valid(i, j, k)) {
                        board[i][j] = k;
                        if (k == 9) {
                            return;
                        }
                        count++;
                        break;
                    }
                }
            }
        }
    }
    if (count == 0) {
        printf("No solution found.\n");
    }
}

int is_valid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if ((i == row && j == col) || (i == col && j == row)) {
                if (board[i][j] == num) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    generate_board();
    print_board();
    solve_board();
    print_board();
    return 0;
}