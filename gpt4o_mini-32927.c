//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessGame;

void initialize_board(ChessGame *game) {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(game->board, initial, sizeof(initial));
}

void print_board(const ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", BOARD_SIZE - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
}

bool is_valid_move(char piece, int src_row, int src_col, int dest_row, int dest_col) {
    // Simplified validation (to be expanded)
    if (piece == 'P') { // White pawn
        return dest_row == src_row + 1 && dest_col == src_col;
    }
    if (piece == 'p') { // Black pawn
        return dest_row == src_row - 1 && dest_col == src_col;
    }
    return true; // Allow other pieces for simplicity
}

bool move_piece(ChessGame *game, int src_row, int src_col, int dest_row, int dest_col) {
    char piece = game->board[src_row][src_col];
    if (piece == ' ') return false; // No piece at source
    if (is_valid_move(piece, src_row, src_col, dest_row, dest_col)) {
        game->board[dest_row][dest_col] = piece; // Move the piece
        game->board[src_row][src_col] = ' '; // Empty the original position
        return true;
    }
    return false;
}

void chess_ai_move(ChessGame *game) {
    // For simplicity, select first valid move found
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            char piece = game->board[row][col];
            if (piece >= 'A' && piece <= 'Z') { // Move white pieces
                for (int new_row = 0; new_row < BOARD_SIZE; new_row++) {
                    for (int new_col = 0; new_col < BOARD_SIZE; new_col++) {
                        if (move_piece(game, row, col, new_row, new_col)) {
                            printf("AI moved piece from (%d, %d) to (%d, %d)\n", row, col, new_row, new_col);
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessGame game;
    initialize_board(&game);

    while (true) {
        print_board(&game);
        int src_row, src_col, dest_row, dest_col;
        char move[6];
        printf("Enter move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        sscanf(move, "%c%d %c%d", &src_col, &src_row, &dest_col, &dest_row);

        src_col -= 'a';
        src_row = BOARD_SIZE - src_row; // Convert to array index
        dest_col -= 'a';
        dest_row = BOARD_SIZE - dest_row;

        if (!move_piece(&game, src_row, src_col, dest_row, dest_col)) {
            printf("Invalid move, try again.\n");
            continue;
        }

        chess_ai_move(&game); // Make the AI move
    }

    return 0;
}