//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12

enum {
    EMPTY = 0,
    WHITE = 1,
    BLACK = 2,
};

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WHITE:
                    printf("W");
                    break;
                case BLACK:
                    printf("B");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    for (int i = 0; i < NUM_PIECES; i++) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y]!= EMPTY);
        board[x][y] = (i % 2)? WHITE : BLACK;
    }
    print_board(board);
    return 0;
}