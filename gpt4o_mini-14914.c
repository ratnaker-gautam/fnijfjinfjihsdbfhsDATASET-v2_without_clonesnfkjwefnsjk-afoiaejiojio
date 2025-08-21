//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

// Define piece types
#define EMPTY '.'
#define PLAYER1 'X'
#define PLAYER2 'O'

// Board structure
char board[SIZE][SIZE];

// Function prototypes
void initialize_board();
void print_board();
int is_valid_move(int, int, int, int, char);
int move_piece(int, int, int, int, char);
int check_winner();

int main() {
    int from_row, from_col, to_row, to_col;
    char player = PLAYER1;
    
    initialize_board();
    
    while (1) {
        print_board();
        
        // Get move from player
        printf("Player %c, enter your move (from_row from_col to_row to_col): ", player);
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        
        // Check if the move is valid
        if (is_valid_move(from_row, from_col, to_row, to_col, player)) {
            move_piece(from_row, from_col, to_row, to_col, player);
            // Check for winner after the move
            if (check_winner() != 0) {
                print_board();
                printf("Player %c wins!\n", check_winner());
                break;
            }
            // Switch player
            player = (player == PLAYER1) ? PLAYER2 : PLAYER1; 
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    return 0;
}

// Initialize the checkers board
void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = PLAYER1;  // Player 1 pieces
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = PLAYER2;  // Player 2 pieces
            } else {
                board[i][j] = EMPTY;    // Empty square
            }
        }
    }
}

// Print the board to console
void print_board() {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if the move is valid
int is_valid_move(int from_row, int from_col, int to_row, int to_col, char player) {
    // Check bounds
    if (from_row < 0 || from_row >= SIZE || from_col < 0 || from_col >= SIZE ||
        to_row < 0 || to_row >= SIZE || to_col < 0 || to_col >= SIZE) {
        return 0;
    }
    
    // Check if the 'from' square has the player's piece
    if (board[from_row][from_col] != player) {
        return 0;
    }
    
    // Check for valid diagonal move
    if ((to_row - from_row == 1 || to_row - from_row == -1) && 
        (to_col - from_col == 1 || to_col - from_col == -1)) {
        if (board[to_row][to_col] == EMPTY) { // Move to an empty square
            return 1;
        }
    }

    // Implement capturing logic
    if ((to_row - from_row == 2 && (to_col - from_col == 2 || to_col - from_col == -2)) ||
        (to_row - from_row == -2 && (to_col - from_col == 2 || to_col - from_col == -2))) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;

        if (board[mid_row][mid_col] != EMPTY && board[mid_row][mid_col] != player) {
            return 1; // Capture move is valid
        }
    }

    return 0; // Invalid move
}

// Move the piece on the board
int move_piece(int from_row, int from_col, int to_row, int to_col, char player) {
    board[to_row][to_col] = player; // Place player piece on target square
    board[from_row][from_col] = EMPTY; // Empty the 'from' square

    // Capture logic
    if (abs(to_row - from_row) == 2) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        board[mid_row][mid_col] = EMPTY; // Remove the captured piece
    }
    
    return 1;
}

// Check for a winner
int check_winner() {
    int player1_count = 0, player2_count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) {
                player1_count++;
            } else if (board[i][j] == PLAYER2) {
                player2_count++;
            }
        }
    }
    
    if (player1_count == 0) return PLAYER2; // Player 2 wins
    if (player2_count == 0) return PLAYER1; // Player 1 wins
    
    return 0; // No winner yet
}