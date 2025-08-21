//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) { // Checkers should only be on black squares
                if (i < 3) {
                    board[i][j] = PLAYER1; // Player 1's pieces
                } else if (i > 4) {
                    board[i][j] = PLAYER2; // Player 2's pieces
                } else {
                    board[i][j] = EMPTY; // Empty squares
                }
            } else {
                board[i][j] = EMPTY; // Empty squares
            }
        }
    }
}

// Print the current board
void print_board() {
    printf("  A B C D E F G H\n"); // Column labels
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1); // Row labels
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if a move is valid
int is_valid_move(int src_row, int src_col, int dest_row, int dest_col, char player) {
    // Check the destination is empty
    if (board[dest_row][dest_col] != EMPTY) return 0;
    
    // Check if moving in a diagonal direction and the step is valid
    if ((dest_row == src_row + 1 || dest_row == src_row - 1) &&
        (dest_col == src_col + 1 || dest_col == src_col - 1)) {
        return 1;
    }

    // Check for jumps
    if ((dest_row == src_row + 2 || dest_row == src_row - 2) &&
        (dest_col == src_col + 2 || dest_col == src_col - 2)) {
        int jumped_row = (src_row + dest_row) / 2;
        int jumped_col = (src_col + dest_col) / 2;
        if (board[jumped_row][jumped_col] != EMPTY &&
            board[jumped_row][jumped_col] != player) {
            return 1; // Valid jump
        }
    }

    return 0; // Invalid move
}

// Move a piece
void move_piece(int src_row, int src_col, int dest_row, int dest_col) {
    // Move the piece
    board[dest_row][dest_col] = board[src_row][src_col];
    board[src_row][src_col] = EMPTY;

    // Check if a jump occurred
    if (abs(dest_row - src_row) == 2) {
        int jumped_row = (src_row + dest_row) / 2;
        int jumped_col = (src_col + dest_col) / 2;
        board[jumped_row][jumped_col] = EMPTY; // Remove the jumped piece
    }
}

// Get player input
void get_move(char player) {
    char src_col, dest_col;
    int src_row, dest_row;

    printf("%c's turn. Enter your move (e.g., A3 B4): ", player);
    scanf(" %c%d %c%d", &src_col, &src_row, &dest_col, &dest_row);

    int src_col_idx = src_col - 'A';
    int dest_col_idx = dest_col - 'A';
    int src_row_idx = src_row - 1; // Convert to 0-indexed
    int dest_row_idx = dest_row - 1;

    if (is_valid_move(src_row_idx, src_col_idx, dest_row_idx, dest_col_idx, player)) {
        move_piece(src_row_idx, src_col_idx, dest_row_idx, dest_col_idx);
    } else {
        printf("Invalid move! Try again.\n");
        get_move(player); // Prompt again
    }
}

// Main game loop
void play_game() {
    char current_player = PLAYER1;

    while (1) {
        print_board();
        get_move(current_player);
        
        // Switch players
        current_player = (current_player == PLAYER1) ? PLAYER2 : PLAYER1; 
    }
}

int main() {
    init_board();
    play_game();
    return 0;
}