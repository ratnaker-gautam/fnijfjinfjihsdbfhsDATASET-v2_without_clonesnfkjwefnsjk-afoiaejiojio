//GEMINI-pro DATASET v1.0 Category: Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Linus Torvalds style:
// - Indentation: 8 spaces per level
// - Braces: Always on a new line
// - Comments: Brief and to the point
// - Variable names: Short and descriptive
// - Function names: Verbs in the imperative mood

// Define the game board size
#define BOARD_SIZE 5

// Define the possible game states
enum game_state {
    PLAYING,
    WON,
    LOST
};

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the current game state
enum game_state state;

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if the game is won
int check_win() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int sum = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            sum += board[i][j];
        }
        if (sum == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        int sum = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            sum += board[i][j];
        }
        if (sum == BOARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int sum1 = 0;
    int sum2 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        sum1 += board[i][i];
        sum2 += board[i][BOARD_SIZE - 1 - i];
    }
    if (sum1 == BOARD_SIZE || sum2 == BOARD_SIZE) {
        return 1;
    }

    return 0;
}

// Check if the game is lost
int check_lost() {
    // Check if the board is full
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }

    // Check if there are any possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                // Check if there is a possible move in the row
                int sum = 0;
                for (int k = 0; k < BOARD_SIZE; k++) {
                    sum += board[i][k];
                }
                if (sum < BOARD_SIZE) {
                    return 0;
                }

                // Check if there is a possible move in the column
                sum = 0;
                for (int k = 0; k < BOARD_SIZE; k++) {
                    sum += board[k][j];
                }
                if (sum < BOARD_SIZE) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

// Make a move
void make_move(int row, int col) {
    board[row][col] = 1;
}

// Play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Set the initial game state
    state = PLAYING;

    // While the game is still playing
    while (state == PLAYING) {
        // Print the game board
        print_board();

        // Get the player's move
        int row, col;
        printf("Enter row and column: ");
        scanf("%d %d", &row, &col);

        // Make the move
        make_move(row, col);

        // Check if the game is won
        if (check_win()) {
            state = WON;
            printf("You win!\n");
        } else if (check_lost()) {
            state = LOST;
            printf("You lose!\n");
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}