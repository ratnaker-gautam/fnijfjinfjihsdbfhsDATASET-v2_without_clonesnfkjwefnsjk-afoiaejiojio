//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 100
#define ALIVE_STATE 1
#define DEAD_STATE 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
} board_t;

void initialize_board(board_t *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = DEAD_STATE;
        }
    }
}

void print_board(board_t board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.board[i][j] == ALIVE_STATE) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_board(board_t *board, board_t new_board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = new_board.board[i][j];
        }
    }
}

int main() {
    board_t board;
    initialize_board(&board);

    print_board(board);

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbors = 0;
            int x = i - 1;
            int y = j - 1;
            if (x >= 0 && y >= 0) {
                neighbors += board.board[x][y];
            }
            x = i + 1;
            y = j - 1;
            if (x < BOARD_SIZE && y >= 0) {
                neighbors += board.board[x][y];
            }
            x = i + 1;
            y = j + 1;
            if (x < BOARD_SIZE && y < BOARD_SIZE) {
                neighbors += board.board[x][y];
            }
            x = i - 1;
            y = j + 1;
            if (x >= 0 && y < BOARD_SIZE) {
                neighbors += board.board[x][y];
            }
            if (board.board[i][j] == ALIVE_STATE && neighbors == 2 || 
                (board.board[i][j] == DEAD_STATE && neighbors == 3)) {
                board.board[i][j] = ALIVE_STATE;
            } else {
                board.board[i][j] = DEAD_STATE;
            }
        }
    }

    print_board(board);

    return 0;
}