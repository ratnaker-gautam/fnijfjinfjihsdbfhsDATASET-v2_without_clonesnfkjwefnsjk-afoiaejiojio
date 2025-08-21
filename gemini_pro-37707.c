//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define BLACK_PLAYER 1
#define WHITE_PLAYER 2
#define EMPTY_SQUARE 0

// Function prototypes
void print_board(int board[BOARD_SIZE][BOARD_SIZE]);
int get_player_move(int board[BOARD_SIZE][BOARD_SIZE], int player);
int make_move(int board[BOARD_SIZE][BOARD_SIZE], int player, int move);
int check_for_winner(int board[BOARD_SIZE][BOARD_SIZE]);

// Main function
int main() {
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY_SQUARE;
            } else if (i < 3) {
                board[i][j] = BLACK_PLAYER;
            } else if (i > 4) {
                board[i][j] = WHITE_PLAYER;
            }
        }
    }

    // Print the initial board
    print_board(board);

    // Main game loop
    int player = BLACK_PLAYER;
    while (1) {
        // Get the player's move
        int move = get_player_move(board, player);

        // Make the move
        if (make_move(board, player, move) == -1) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Print the updated board
        print_board(board);

        // Check for a winner
        int winner = check_for_winner(board);
        if (winner != EMPTY_SQUARE) {
            if (winner == BLACK_PLAYER) {
                printf("Black wins!\n");
            } else if (winner == WHITE_PLAYER) {
                printf("White wins!\n");
            }
            break;
        }

        // Switch players
        player = (player == BLACK_PLAYER) ? WHITE_PLAYER : BLACK_PLAYER;
    }

    return 0;
}

// Function to print the game board
void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY_SQUARE) {
                printf(". ");
            } else if (board[i][j] == BLACK_PLAYER) {
                printf("B ");
            } else if (board[i][j] == WHITE_PLAYER) {
                printf("W ");
            }
        }
        printf("\n");
    }
}

// Function to get the player's move
int get_player_move(int board[BOARD_SIZE][BOARD_SIZE], int player) {
    int move;

    while (1) {
        printf("Enter your move (e.g. 0,0): ");
        scanf(" %d", &move);

        // Check if the move is valid
        if (move < 0 || move > 63 || board[move / 8][move % 8] != player) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        break;
    }

    return move;
}

// Function to make the player's move
int make_move(int board[BOARD_SIZE][BOARD_SIZE], int player, int move) {
    int row = move / 8;
    int col = move % 8;

    // Check if the move is a jump
    if (abs(board[row][col] - board[row + 1][col + 1]) == 1 && board[row + 1][col + 1] == EMPTY_SQUARE) {
        // Make the jump
        board[row][col] = EMPTY_SQUARE;
        board[row + 1][col + 1] = player;
        board[row + 2][col + 2] = EMPTY_SQUARE;
    } else {
        // Make the regular move
        board[row][col] = EMPTY_SQUARE;
        board[row + 1][col] = player;
    }

    return 0;
}

// Function to check for a winner
int check_for_winner(int board[BOARD_SIZE][BOARD_SIZE]) {
    int black_count = 0;
    int white_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK_PLAYER) {
                black_count++;
            } else if (board[i][j] == WHITE_PLAYER) {
                white_count++;
            }
        }
    }

    if (black_count == 0) {
        return WHITE_PLAYER;
    } else if (white_count == 0) {
        return BLACK_PLAYER;
    } else {
        return EMPTY_SQUARE;
    }
}