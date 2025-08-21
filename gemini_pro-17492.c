//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER1_WINS 1
#define PLAYER2_WINS 2
#define DRAW 3

// Function to print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
int check_win(char player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return player == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[j][i] == player) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return player == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
        }
    }

    // Check diagonals
    int count_l2r = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == player) {
            count_l2r++;
        }
    }
    if (count_l2r == BOARD_SIZE) {
        return player == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }

    int count_r2l = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][BOARD_SIZE - 1 - i] == player) {
            count_r2l++;
        }
    }
    if (count_r2l == BOARD_SIZE) {
        return player == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }

    // Check for a draw
    int count_empty = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                count_empty++;
            }
        }
    }
    if (count_empty == 0) {
        return DRAW;
    }

    // No winner yet
    return GAME_IN_PROGRESS;
}

// Function to get the player's move
int get_move(char player) {
    int move;
    while (1) {
        printf("Enter your move (1-%d): ", BOARD_SIZE * BOARD_SIZE);
        scanf("%d", &move);
        if (move < 1 || move > BOARD_SIZE * BOARD_SIZE) {
            printf("Invalid move. Please try again.\n");
        } else if (board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] != ' ') {
            printf("That square is already occupied. Please try again.\n");
        } else {
            break;
        }
    }
    return move;
}

// Main game loop
int main() {
    // Initialize the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Determine which player goes first
    char player = PLAYER1;

    // Main game loop
    while (1) {
        // Print the game board
        print_board();

        // Get the player's move
        int move = get_move(player);

        // Update the game board
        board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] = player;

        // Check if the player has won
        int game_state = check_win(player);

        // If the player has won, print the winner and break out of the loop
        if (game_state == PLAYER1_WINS || game_state == PLAYER2_WINS) {
            printf("%c wins!\n", player);
            break;
        }

        // If the game is a draw, print a message and break out of the loop
        if (game_state == DRAW) {
            printf("Draw!\n");
            break;
        }

        // Switch to the other player
        player = player == PLAYER1 ? PLAYER2 : PLAYER1;
    }

    return 0;
}