//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define X 1
#define O 2
#define EMPTY 0

int main() {
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};

    // Initialize the player and AI moves
    int player = X;
    int ai = O;

    // Print the game board
    printf("  1 | 2 | 3\n");
    printf("  ---------\n");
    printf("  4 | 5 | 6\n");
    printf("  ---------\n");
    printf("  7 | 8 | 9\n");

    // Play the game
    while (1) {
        // Print the current board state
        printf("\nCurrent board state:\n");
        print_board(board);

        // Get the player's move
        int move = get_move(board, player);
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

        // Check if the player has won
        if (check_win(board, player)) {
            printf("Player wins!\n");
            break;
        }

        // Check if the game is a draw
        if (check_draw(board)) {
            printf("Draw!\n");
            break;
        }

        // Get the AI's move
        int ai_move = get_move(board, ai);
        board[ai_move / BOARD_SIZE][ai_move % BOARD_SIZE] = ai;

        // Check if the AI has won
        if (check_win(board, ai)) {
            printf("AI wins!\n");
            break;
        }
    }

    return 0;
}

// Function to print the game board
void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == X) {
                printf("X");
            } else if (board[i][j] == O) {
                printf("O");
            } else {
                printf(" ");
            }
            if (j < BOARD_SIZE - 1) {
                printf(" | ");
            }
        }
        if (i < BOARD_SIZE - 1) {
            printf("\n  ---------\n");
        }
    }
}

// Function to get the player's move
int get_move(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int move;
    do {
        printf("Player %d, enter a move (1-9): ", player);
        scanf("%d", &move);
    } while (!is_valid_move(board, move));
    return move;
}

// Function to check if a move is valid
int is_valid_move(int board[BOARD_SIZE][BOARD_SIZE], int move) {
    return (move >= 1 && move <= 9 && board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY);
}

// Function to check if a player has won
int check_win(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    } else if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

// Function to check if the game is a draw
int check_draw(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}