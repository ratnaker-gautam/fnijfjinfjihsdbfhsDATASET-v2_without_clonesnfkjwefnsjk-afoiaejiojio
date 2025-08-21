//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

// Structure to represent the state of the chessboard
typedef struct {
    char squares[BOARD_SIZE][BOARD_SIZE];
} Board;

// Function to initialize the chessboard
void initialize_board(Board *board) {
    memset(board->squares, EMPTY, sizeof(board->squares));
    board->squares[0][0] = board->squares[0][7] = WHITE;  // Rooks
    board->squares[0][1] = board->squares[0][6] = WHITE;  // Knights
    board->squares[0][2] = board->squares[0][5] = WHITE;  // Bishops
    board->squares[0][3] = WHITE;  // Queen
    board->squares[0][4] = WHITE;  // King

    board->squares[7][0] = board->squares[7][7] = BLACK;  // Rooks
    board->squares[7][1] = board->squares[7][6] = BLACK;  // Knights
    board->squares[7][2] = board->squares[7][5] = BLACK;  // Bishops
    board->squares[7][3] = BLACK;  // Queen
    board->squares[7][4] = BLACK;  // King

    for (int i = 0; i < BOARD_SIZE; ++i) {
        board->squares[1][i] = WHITE; // White Pawns
        board->squares[6][i] = BLACK; // Black Pawns
    }
}

// Function to print the chessboard
void print_board(const Board *board) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int r = 0; r < BOARD_SIZE; ++r) {
        printf("%d|", 8 - r);
        for (int c = 0; c < BOARD_SIZE; ++c) {
            printf("%c ", board->squares[r][c]);
        }
        printf("|\n");
    }
    printf(" +----------------\n");
}

// Utility function to check if a move is within board limits
bool is_valid_move(int from_row, int from_col, int to_row, int to_col) {
    return (from_row >= 0 && from_row < BOARD_SIZE &&
            from_col >= 0 && from_col < BOARD_SIZE &&
            to_row >= 0 && to_row < BOARD_SIZE &&
            to_col >= 0 && to_col < BOARD_SIZE);
}

// Function to make a move
bool move_piece(Board *board, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(from_row, from_col, to_row, to_col)) {
        return false; // Invalid move
    }
    if (board->squares[from_row][from_col] == EMPTY) {
        return false; // No piece at source
    }
    // Move the piece
    board->squares[to_row][to_col] = board->squares[from_row][from_col];
    board->squares[from_row][from_col] = EMPTY;
    return true;
}

// Function to play the game
void play_game() {
    Board board;
    initialize_board(&board);
    print_board(&board);

    char input[5];
    while (true) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        int from_col = input[0] - 'a';
        int from_row = 8 - (input[1] - '0');
        int to_col = input[3] - 'a';
        int to_row = 8 - (input[4] - '0');

        if (move_piece(&board, from_row, from_col, to_row, to_col)) {
            print_board(&board);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    play_game();
    return 0;
}