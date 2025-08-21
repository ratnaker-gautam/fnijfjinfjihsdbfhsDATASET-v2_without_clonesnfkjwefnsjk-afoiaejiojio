//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define BOARD_SIZE 10
#define PLAYER_SYMBOL 'X'
#define COMPUTER_SYMBOL 'O'
#define EMPTY_SYMBOL ' '

// Function prototypes
int check_winner(char board[BOARD_SIZE][BOARD_SIZE]);
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_SYMBOL;
        }
    }

    // Print the welcome message
    printf("Welcome to Tic-Tac-Toe!\n");

    // Start the game loop
    while (1) {
        // Print the game board
        print_board(board);

        // Get the player's move
        player_move(board);

        // Check if the player has won
        int winner = check_winner(board);
        if (winner == PLAYER_SYMBOL) {
            printf("Congratulations! You win!\n");
            break;
        }

        // Get the computer's move
        computer_move(board);

        // Check if the computer has won
        winner = check_winner(board);
        if (winner == COMPUTER_SYMBOL) {
            printf("Sorry, you lose...\n");
            break;
        }

        // Check for a tie
        int tie = 1;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == EMPTY_SYMBOL) {
                    tie = 0;
                    break;
                }
            }
        }
        if (tie) {
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}

// Function to check for a winner
int check_winner(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for horizontal wins
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY_SYMBOL && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check for vertical wins
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != EMPTY_SYMBOL && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check for diagonal wins
    if (board[0][0] != EMPTY_SYMBOL && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[2][0] != EMPTY_SYMBOL && board[2][0] == board[1][1] && board[1][1] == board[0][2]) {
        return board[2][0];
    }

    // No winner yet
    return 0;
}

// Function to print the game board
void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to get the player's move
void player_move(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    do {
        printf("Enter your move (row, column): ");
        scanf("%d %d", &row, &col);
    } while (!valid_move(board, row, col));

    board[row][col] = PLAYER_SYMBOL;
}

// Function to get the computer's move
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    do {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
    } while (!valid_move(board, row, col));

    board[row][col] = COMPUTER_SYMBOL;
}

// Function to check if a move is valid
int valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY_SYMBOL;
}