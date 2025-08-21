//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Board representation
typedef struct {
    int cells[8][8];  // 0: empty, 1: white, -1: black
} board_t;

// Initialize the board
void init_board(board_t *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (i < 3) {
                board->cells[i][j] = -1;  // Black pieces
            } else if (i >= 5) {
                board->cells[i][j] = 1;  // White pieces
            } else {
                board->cells[i][j] = 0;  // Empty cells
            }
        }
    }
}

// Print the board
void print_board(board_t *board) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < 8; j++) {
            switch (board->cells[i][j]) {
                case 0:
                    printf("· ");
                    break;
                case 1:
                    printf("W ");
                    break;
                case -1:
                    printf("B ");
                    break;
            }
        }
        printf("\n");
    }
}

// Check if a move is valid
int is_valid_move(board_t *board, int from_row, int from_col, int to_row, int to_col) {
    int curr_player = board->cells[from_row][from_col];
    if (curr_player == 0) {
        return 0;  // No piece at the starting position
    }
    int delta_row = to_row - from_row;
    int delta_col = to_col - from_col;
    if (abs(delta_row) != 1 || abs(delta_col) != 1) {
        return 0;  // Diagonal moves are invalid
    }
    if (curr_player == 1) {  // White
        if (delta_row != 1) {
            return 0;  // White can only move forward
        }
    } else {  // Black
        if (delta_row != -1) {
            return 0;  // Black can only move backward
        }
    }
    if (board->cells[to_row][to_col] != 0) {
        return 0;  // Cannot move to a non-empty square
    }
    return 1;
}

// Make a move on the board
void make_move(board_t *board, int from_row, int from_col, int to_row, int to_col) {
    board->cells[to_row][to_col] = board->cells[from_row][from_col];
    board->cells[from_row][from_col] = 0;
}

// Check if a player has won
int check_winner(board_t *board) {
    int white_count = 0;
    int black_count = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->cells[i][j] == 1) {
                white_count++;
            } else if (board->cells[i][j] == -1) {
                black_count++;
            }
        }
    }
    if (white_count == 0) {
        return -1;  // Black wins
    } else if (black_count == 0) {
        return 1;  // White wins
    } else {
        return 0;  // No winner yet
    }
}

// Play a game of checkers
void play_game() {
    board_t board;
    init_board(&board);

    int game_over = 0;
    int current_player = 1;  // White starts first

    while (!game_over) {
        print_board(&board);

        printf("%s's turn:\n", current_player == 1 ? "White" : "Black");

        // Get the player's move
        int from_row, from_col, to_row, to_col;
        printf("Enter the starting position (row, column): ");
        scanf("%d %d", &from_row, &from_col);
        printf("Enter the destination position (row, column): ");
        scanf("%d %d", &to_row, &to_col);

        // Check if the move is valid
        if (!is_valid_move(&board, from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
            printf("Invalid move!\n");
            continue;
        }

        // Make the move
        make_move(&board, from_row - 1, from_col - 1, to_row - 1, to_col - 1);

        // Check if there is a winner
        game_over = check_winner(&board);

        // Switch to the other player
        current_player *= -1;
    }

    print_board(&board);

    if (game_over == 1) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }
}

int main() {
    play_game();
    return 0;
}