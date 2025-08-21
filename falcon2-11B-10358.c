//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define MAX_BOARD_SIZE 25

typedef struct {
    char board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    int current_player;
    int current_spot;
    int current_num;
    int game_state;
} BingoBoard;

int is_valid_spot(int row, int col, BingoBoard *board) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
        return 1;
    }
    return 0;
}

int is_valid_num(int num, BingoBoard *board) {
    for (int i = 0; i < NUM_COLS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            if (board->board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    BingoBoard board;
    memset(board.board, 0, sizeof(board.board));

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int num = rand() % 10 + 1;
            if (is_valid_spot(i, j, &board) && is_valid_num(num, &board)) {
                board.board[i][j] = num;
            }
        }
    }

    int current_player = 1;
    int current_num = 1;
    int game_state = 0;

    printf("Welcome to the C Bingo Simulator!\n");

    while (game_state == 0) {
        printf("Player %d's turn.\n", current_player);
        printf("Spot: ");
        scanf("%d", &board.current_spot);
        if (is_valid_spot(board.current_spot, board.current_player, &board)) {
            printf("Number: ");
            scanf("%d", &board.current_num);
            if (is_valid_num(board.current_num, &board)) {
                board.current_player = (board.current_player + 1) % 2;
                board.current_spot = (board.current_spot + 1) % NUM_COLS;
                board.current_num = (board.current_num + 1) % 10;
                game_state = 1;
            }
        } else {
            printf("Invalid spot or number.\n");
        }
    }

    while (game_state == 1) {
        printf("Bingo!\n");
        game_state = 2;
    }

    while (game_state == 2) {
        printf("Player %d's turn.\n", current_player);
        printf("Spot: ");
        scanf("%d", &board.current_spot);
        if (is_valid_spot(board.current_spot, board.current_player, &board)) {
            printf("Number: ");
            scanf("%d", &board.current_num);
            if (is_valid_num(board.current_num, &board)) {
                board.current_player = (board.current_player + 1) % 2;
                board.current_spot = (board.current_spot + 1) % NUM_COLS;
                board.current_num = (board.current_num + 1) % 10;
                game_state = 1;
            }
        } else {
            printf("Invalid spot or number.\n");
        }
    }

    return 0;
}