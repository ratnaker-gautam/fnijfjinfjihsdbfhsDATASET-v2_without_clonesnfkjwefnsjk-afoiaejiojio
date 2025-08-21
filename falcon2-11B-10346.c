//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_CARDS 10
#define BOARD_SIZE 5

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int is_bingo(int board[BOARD_SIZE][BOARD_SIZE], int num) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

void generate_random_board() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = get_random_number(1, BOARD_SIZE);
        }
    }
    return;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
    generate_random_board();
    print_board(board);
    printf("\n");
    int num = 0;
    while (num!= BOARD_SIZE * BOARD_SIZE) {
        num = get_random_number(1, BOARD_SIZE * BOARD_SIZE);
        if (is_bingo(board, num)) {
            printf("Bingo!\n");
            break;
        }
    }
    return 0;
}