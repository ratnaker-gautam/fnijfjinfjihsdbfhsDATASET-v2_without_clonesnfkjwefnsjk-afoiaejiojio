//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define MAX_MOVES 100
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_CELL '.'

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY_CELL) {
        return 1;
    }
    return 0;
}

int get_empty_cells_count(char board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY_CELL) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE] = { {EMPTY_CELL} };
    int moves = 0;
    int player = 1; // X starts first

    while (moves < MAX_MOVES) {
        system("clear");
        print_board(board);
        printf("Player %c's turn.\n", PLAYER_X + (player - 1));
        printf("Enter your move (row and column): ");
        scanf("%d %d", &board[player][player], &player);

        if (!is_valid_move(board, board[player][player], player)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        board[player][player] = PLAYER_X + (player - 1);
        moves++;

        int empty_cells_count = get_empty_cells_count(board);
        if (empty_cells_count == 0) {
            printf("Tie game.\n");
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    if (moves == MAX_MOVES) {
        printf("Too many moves. No winner.\n");
    } else {
        printf("Player %c wins!\n", PLAYER_X + (player - 1));
    }

    return 0;
}