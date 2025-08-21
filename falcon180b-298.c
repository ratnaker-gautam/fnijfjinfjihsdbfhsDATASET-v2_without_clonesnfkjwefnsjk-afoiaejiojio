//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 9
#define MAX_ATTEMPTS 10000

int board[SIZE][SIZE];
int attempts = 0;

int is_valid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    int start_row = (row - row % 3) / 3 * 3;
    int start_col = (col - col % 3) / 3 * 3;
    for (i = start_row; i < start_row + 3; i++) {
        for (j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf("_");
            } else {
                printf("%d", board[i][j]);
            }
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
    print_board();
    int row, col, num;
    while (attempts < MAX_ATTEMPTS) {
        row = rand() % SIZE;
        col = rand() % SIZE;
        if (board[row][col] == 0) {
            continue;
        }
        num = rand() % 9 + 1;
        if (!is_valid(row, col, num)) {
            continue;
        }
        board[row][col] = num;
        attempts++;
        print_board();
        if (attempts == SIZE * SIZE) {
            printf("Solution found!\n");
            return 0;
        }
    }
    printf("No solution found after %d attempts.\n", MAX_ATTEMPTS);
    return 1;
}