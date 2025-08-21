//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BINGO 25

int bingo_board[NUM_ROWS][NUM_COLS];
int called_numbers[NUM_BINGO];

void generate_bingo_board(int board[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = rand() % 75 + 1;
        }
    }
}

void print_bingo_board(int board[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void call_bingo_number(int num) {
    int i;
    for (i = 0; i < NUM_BINGO; i++) {
        if (called_numbers[i] == num) {
            printf("Bingo!\n");
            exit(0);
        }
    }
    called_numbers[NUM_BINGO - 1] = num;
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            bingo_board[i][j] = rand() % 75 + 1;
        }
    }
    print_bingo_board(bingo_board);
    int called_count = 0;
    while (called_count < NUM_BINGO) {
        int num = rand() % 75 + 1;
        if (num == 0) {
            num = 1;
        }
        call_bingo_number(num);
        called_count++;
    }
    return 0;
}