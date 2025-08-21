//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Board size
#define SIZE 8

// Player pieces
#define PLAYER1_PIECE 'X'
#define PLAYER2_PIECE 'O'
#define EMPTY_SPACE ' '

// Game states
#define PLAYER1_TURN 1
#define PLAYER2_TURN 2
#define DRAW 3
#define INVALID_MOVE -1

// Function declarations
void print_board(char board[SIZE][SIZE]);
int get_valid_moves(char board[SIZE][SIZE], int player, int moves[][2]);
int make_move(char board[SIZE][SIZE], int player, int move[2]);
int check_winner(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int player, int depth, int *best_move);

// Main function
int main() {
    // Initialize the game board
    char board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY_SPACE;
            } else {
                if (i < 3) {
                    board[i][j] = PLAYER2_PIECE;
                } else if (i >= 5) {
                    board[i][j] = PLAYER1_PIECE;
                } else {
                    board[i][j] = EMPTY_SPACE;
                }
            }
        }
    }

    // Initialize the game state
    int player = PLAYER1_TURN;
    int winner = 0;

    // Game loop
    while (winner == 0) {
        // Print the game board
        print_board(board);

        // Get the valid moves for the current player
        int moves[SIZE * SIZE][2];
        int num_moves = get_valid_moves(board, player, moves);

        // If there are no valid moves, it's a draw
        if (num_moves == 0) {
            winner = DRAW;
            break;
        }

        // Get the player's move
        int move[2];
        printf("Player %d's turn: ", player);
        scanf("%d %d", &move[0], &move[1]);

        // Validate the move
        int valid = make_move(board, player, move);
        if (valid == INVALID_MOVE) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Check if the move results in a win
        winner = check_winner(board);

        // Switch to the other player's turn
        player = (player == PLAYER1_TURN) ? PLAYER2_TURN : PLAYER1_TURN;
    }

    // Print the game result
    switch (winner) {
        case PLAYER1_TURN:
            printf("Player 1 wins!\n");
            break;
        case PLAYER2_TURN:
            printf("Player 2 wins!\n");
            break;
        case DRAW:
            printf("It's a draw!\n");
            break;
    }

    return 0;
}

// Function to print the game board
void print_board(char board[SIZE][SIZE]) {
    printf("\n  ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to get the valid moves for a given player
int get_valid_moves(char board[SIZE][SIZE], int player, int moves[][2]) {
    int num_moves = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == (player == PLAYER1_TURN ? PLAYER1_PIECE : PLAYER2_PIECE)) {
                // Check for forward diagonal moves
                if (i + 1 < SIZE && j + 1 < SIZE && board[i + 1][j + 1] == EMPTY_SPACE) {
                    moves[num_moves][0] = i;
                    moves[num_moves][1] = j;
                    num_moves++;
                }
                // Check for backward diagonal moves
                if (i - 1 >= 0 && j + 1 < SIZE && board[i - 1][j + 1] == EMPTY_SPACE) {
                    moves[num_moves][0] = i;
                    moves[num_moves][1] = j;
                    num_moves++;
                }
                // Check for jump diagonal moves
                if (i + 2 < SIZE && j + 2 < SIZE && board[i + 1][j + 1] == (player == PLAYER1_TURN ? PLAYER2_PIECE : PLAYER1_PIECE) && board[i + 2][j + 2] == EMPTY_SPACE) {
                    moves[num_moves][0] = i;
                    moves[num_moves][1] = j;
                    num_moves++;
                }
                // Check for backward jump diagonal moves
                if (i - 2 >= 0 && j + 2 < SIZE && board[i - 1][j + 1] == (player == PLAYER1_TURN ? PLAYER2_PIECE : PLAYER1_PIECE) && board[i - 2][j + 2] == EMPTY_SPACE) {
                    moves[num_moves][0] = i;
                    moves[num_moves][1] = j;
                    num_moves++;
                }
            }
        }
    }
    return num_moves;
}

// Function to make a move for a given player
int make_move(char board[SIZE][SIZE], int player, int move[2]) {
    int i = move[0];
    int j = move[1];

    // Check if the move is valid
    if (board[i][j] != (player == PLAYER1_TURN ? PLAYER1_PIECE : PLAYER2_PIECE)) {
        return INVALID_MOVE;
    }

    // Make the move
    board[i][j] = EMPTY_SPACE;
    if (abs(i - move[0]) == 2) {
        board[(i + move[0]) / 2][(j + move[1]) / 2] = EMPTY_SPACE;
    }
    if (player == PLAYER1_TURN) {
        if (i == 0) {
            board[i][j] = PLAYER1_PIECE + 32; // Promote to king
        }
    } else {
        if (i == 7) {
            board[i][j] = PLAYER2_PIECE + 32; // Promote to king
        }
    }

    return 0;
}

// Function to check if a player has won
int check_winner(char board[SIZE][SIZE]) {
    int num_player1_pieces = 0;
    int num_player2_pieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1_PIECE || board[i][j] == PLAYER1_PIECE + 32) {
                num_player1_pieces++;
            } else if (board[i][j] == PLAYER2_PIECE || board[i][j] == PLAYER2_PIECE + 32) {
                num_player2_pieces++;
            }
        }
    }
    if (num_player1_pieces == 0) {
        return PLAYER2_TURN;
    } else if (num_player2_pieces == 0) {
        return PLAYER1_TURN;
    } else {
        return 0;
    }
}