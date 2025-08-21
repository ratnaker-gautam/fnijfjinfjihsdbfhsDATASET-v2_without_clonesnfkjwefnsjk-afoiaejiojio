//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_TO_WIN 4

// Keep track of the game board and the current player
char board[NUM_ROWS][NUM_COLS];
int current_player;

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
    }
}

// Function to get the next move from the current player
int get_move() {
    int move;
    printf("Player %d, enter your move (1-%d): ", current_player, NUM_COLS);
    scanf("%d", &move);
    return move;
}

// Function to check if the move is valid
int is_valid_move(int move) {
    return move >= 1 && move <= NUM_COLS && board[0][move - 1] == ' ';
}

// Function to drop the piece into the board
void drop_piece(int move) {
    int row = NUM_ROWS - 1;
    while (row >= 0 && board[row][move - 1] == ' ') {
        row--;
    }
    board[row + 1][move - 1] = current_player == 1 ? 'X' : 'O';
}

// Function to check if the current player has won
int has_won() {
    // Check horizontally
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
                return 1;
            }
        }
    }

    // Check vertically
    for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
                return 1;
            }
        }
    }

    // Check diagonally (top-left to bottom-right)
    for (int i = NUM_TO_WIN - 1; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i - 1][j + 1] && board[i][j] == board[i - 2][j + 2] && board[i][j] == board[i - 3][j + 3]) {
                return 1;
            }
        }
    }

    // Check diagonally (bottom-left to top-right)
    for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
        for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
                return 1;
            }
        }
    }

    return 0;
}

// Function to switch the current player
void switch_player() {
    current_player = current_player == 1 ? 2 : 1;
}

// Main game loop
int main() {
    // Initialize the game board and the current player
    init_board();
    current_player = 1;

    // Game loop
    while (!has_won()) {
        // Print the game board
        print_board();

        // Get the next move from the current player
        int move = get_move();

        // Check if the move is valid
        if (!is_valid_move(move)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Drop the piece into the board
        drop_piece(move);

        // Check if the current player has won
        if (has_won()) {
            break;
        }

        // Switch the current player
        switch_player();
    }

    // Print the game board
    print_board();

    // Announce the winner
    printf("Player %d wins!\n", current_player);

    return 0;
}