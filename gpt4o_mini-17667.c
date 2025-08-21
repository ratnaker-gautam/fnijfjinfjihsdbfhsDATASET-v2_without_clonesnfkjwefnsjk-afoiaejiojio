//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[SIZE][SIZE];

// Function to initialize the board with pieces
void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = PLAYER1; // Player 1 pieces
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = PLAYER2; // Player 2 pieces
            } else {
                board[i][j] = EMPTY; // Empty spaces
            }
        }
    }
}

// Function to print the board
void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the move is valid
int is_valid_move(int start_row, int start_col, int end_row, int end_col, char player) {
    if (end_row < 0 || end_row >= SIZE || end_col < 0 || end_col >= SIZE)
        return 0; // Out of bounds
    if (board[end_row][end_col] != EMPTY)
        return 0; // Target square not empty
    if (player == PLAYER1 && start_row >= end_row)
        return 0; // Player 1 can only move down
    if (player == PLAYER2 && start_row <= end_row)
        return 0; // Player 2 can only move up

    // Check for diagonal move
    if (abs(start_row - end_row) == 1 && abs(start_col - end_col) == 1)
        return 1; // Valid move
    return 0; // Invalid move
}

// Function to move a piece
void move_piece(int start_row, int start_col, int end_row, int end_col) {
    board[end_row][end_col] = board[start_row][start_col];
    board[start_row][start_col] = EMPTY;
}

// Function for player’s turn
void player_turn(char player) {
    int start_row, start_col, end_row, end_col;
    
    while (1) {
        printf("Player %c, enter your move (e.g., 2a 3b): ", player);
        char start_pos[3], end_pos[3];
        scanf("%s %s", start_pos, end_pos);
        
        start_row = start_pos[0] - '1';
        start_col = start_pos[1] - 'a';
        end_row = end_pos[0] - '1';
        end_col = end_pos[1] - 'a';
        
        if (is_valid_move(start_row, start_col, end_row, end_col, player)) {
            move_piece(start_row, start_col, end_row, end_col);
            break; // Move was successful
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

// Main function to run the game
int main() {
    initialize_board();
    char current_player = PLAYER1;
    
    while (1) {
        print_board();
        player_turn(current_player);
        
        // Switch the player
        current_player = (current_player == PLAYER1) ? PLAYER2 : PLAYER1;
    }

    return 0;
}