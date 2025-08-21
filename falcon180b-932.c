//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define TOTAL_NUMBERS (SIZE * SIZE)

void generate_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    int count = 0;
    while (count < TOTAL_NUMBERS) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (board[i][j] == 0) {
            board[i][j] = 1;
            count++;
        }
    }
}

int is_valid(int board[SIZE][SIZE], int i, int j, int num) {
    int k;
    for (k = 0; k < SIZE; k++) {
        if (board[i][k] == num || board[k][j] == num) {
            return 0;
        }
    }
    int x = (i / 3) * 3;
    int y = (j / 3) * 3;
    for (k = x; k < x + 3; k++) {
        for (int l = y; l < y + 3; l++) {
            if (board[k][l] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    generate_board(board);
    printf("Initial board:\n");
    print_board(board);
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                int num = rand() % TOTAL_NUMBERS;
                while (!is_valid(board, i, j, num)) {
                    num = rand() % TOTAL_NUMBERS;
                }
                board[i][j] = num;
            }
        }
    }
    printf("Solved board:\n");
    print_board(board);
    return 0;
}