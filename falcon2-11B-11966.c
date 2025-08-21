//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card
#define BINGO_SIZE 5
#define BINGO_MAX 25

int bingo_card[BINGO_SIZE][BINGO_MAX];

void print_card(int card[BINGO_SIZE][BINGO_MAX]) {
    for(int i = 0; i < BINGO_SIZE; i++) {
        for(int j = 0; j < BINGO_MAX; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void print_board(int board[BINGO_SIZE][BINGO_MAX]) {
    for(int i = 0; i < BINGO_SIZE; i++) {
        for(int j = 0; j < BINGO_MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Generate a random bingo card
    for(int i = 0; i < BINGO_SIZE; i++) {
        for(int j = 0; j < BINGO_MAX; j++) {
            bingo_card[i][j] = rand() % 25;
        }
    }

    // Print the bingo card
    print_card(bingo_card);

    // Generate a random bingo board
    int board[BINGO_SIZE][BINGO_MAX];
    for(int i = 0; i < BINGO_SIZE; i++) {
        for(int j = 0; j < BINGO_MAX; j++) {
            board[i][j] = rand() % 25;
        }
    }

    // Print the bingo board
    print_board(board);

    return 0;
}