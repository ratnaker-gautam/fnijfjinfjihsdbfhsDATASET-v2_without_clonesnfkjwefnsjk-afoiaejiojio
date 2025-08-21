//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROWS 3
#define MAX_COLS 3
#define MAX_MOVES 9

enum player_t {
    PLAYER_X,
    PLAYER_O,
    PLAYER_EMPTY
};

typedef struct {
    enum player_t player;
    int row;
    int col;
} move_t;

void print_board(move_t board[MAX_ROWS][MAX_COLS]) {
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            switch (board[row][col].player) {
                case PLAYER_X:
                    printf("X");
                    break;
                case PLAYER_O:
                    printf("O");
                    break;
                case PLAYER_EMPTY:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }
}

void make_move(move_t board[MAX_ROWS][MAX_COLS], int row, int col, enum player_t player) {
    board[row][col].player = player;
}

void get_move(move_t board[MAX_ROWS][MAX_COLS], int* row, int* col, enum player_t player) {
    int row_index = rand() % MAX_ROWS;
    int col_index = rand() % MAX_COLS;
    while (board[row_index][col_index].player != PLAYER_EMPTY) {
        row_index = rand() % MAX_ROWS;
        col_index = rand() % MAX_COLS;
    }
    *row = row_index;
    *col = col_index;
    make_move(board, row_index, col_index, player);
}

int check_win(move_t board[MAX_ROWS][MAX_COLS]) {
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            if (board[row][col].player == PLAYER_EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    move_t board[MAX_ROWS][MAX_COLS] = {
        {PLAYER_EMPTY, PLAYER_EMPTY, PLAYER_EMPTY},
        {PLAYER_EMPTY, PLAYER_EMPTY, PLAYER_EMPTY},
        {PLAYER_EMPTY, PLAYER_EMPTY, PLAYER_EMPTY}
    };

    enum player_t player = PLAYER_X;

    while (1) {
        print_board(board);
        int row, col;
        get_move(board, &row, &col, player);
        player = player == PLAYER_X ? PLAYER_O : PLAYER_X;
        if (check_win(board)) {
            printf("Player %c wins!\n", player == PLAYER_X ? 'X' : 'O');
            break;
        }
    }

    return 0;
}