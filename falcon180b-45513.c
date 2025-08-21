//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_CARDS 8

enum {
    EMPTY = 0,
    REVEALED = 1,
    MATCHED = 2
};

void init_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void place_cards(int board[ROWS][COLS], int cards[NUM_CARDS]) {
    int num_placed = 0;
    while (num_placed < NUM_CARDS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col] == EMPTY) {
            board[row][col] = cards[num_placed];
            num_placed++;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == EMPTY) {
                printf("-");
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
    int board[ROWS][COLS];
    int cards[NUM_CARDS] = {1, 2, 3, 4, 5, 6, 7, 8};
    init_board(board);
    place_cards(board, cards);
    print_board(board);
    return 0;
}