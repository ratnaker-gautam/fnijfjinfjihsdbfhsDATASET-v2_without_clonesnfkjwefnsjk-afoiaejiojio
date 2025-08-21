//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_ATTEMPTS 1000
#define MAX_BACKTRACKS 1000

int board[MAX_SIZE][MAX_SIZE];
int attempts = 0;
int backtracks = 0;

void print_board() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int x, int y, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[x][i] == num || board[i][y] == num) {
            return 0;
        }
    }
    int box_x = x - x % 3;
    int box_y = y - y % 3;
    for (i = box_x; i < box_x + 3; i++) {
        for (j = box_y; j < box_y + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int backtrack() {
    int i, j;
    if (attempts > MAX_ATTEMPTS) {
        return 0;
    }
    attempts++;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (is_valid(i, j, num)) {
                    board[i][j] = num;
                    if (fill_board() == 1) {
                        return 1;
                    }
                    board[i][j] = 0;
                    num++;
                }
            }
        }
    }
    return 0;
}

int fill_board() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int i, j, num;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            num = rand() % 9 + 1;
            while (!is_valid(i, j, num)) {
                num = rand() % 9 + 1;
            }
            board[i][j] = num;
        }
    }
    print_board();
    backtrack();
    if (fill_board() == 1) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    return 0;
}