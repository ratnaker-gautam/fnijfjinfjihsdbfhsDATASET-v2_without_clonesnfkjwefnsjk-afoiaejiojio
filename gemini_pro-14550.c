//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: synchronous
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

// Function to check if the game is over
int isGameOver(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for a win
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check for a diagonal win
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    // Check for a tie
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }

    return -1;
}

// Function to evaluate the board for the AI
int evaluateBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for a win
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER1) {
                return 10;
            } else if (board[i][0] == PLAYER2) {
                return -10;
            }
        }
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == PLAYER1) {
                return 10;
            } else if (board[0][i] == PLAYER2) {
                return -10;
            }
        }
    }

    // Check for a diagonal win
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER1) {
            return 10;
        } else if (board[0][0] == PLAYER2) {
            return -10;
        }
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER1) {
            return 10;
        } else if (board[0][2] == PLAYER2) {
            return -10;
        }
    }

    // Check for a tie
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }

    return 0;
}

// Function to find the best move for the AI
int findBestMove(char board[BOARD_SIZE][BOARD_SIZE], int depth, int alpha, int beta, int maximizingPlayer) {
    // Check if the game is over
    int gameOver = isGameOver(board);
    if (gameOver != 0) {
        return gameOver;
    }

    // Evaluate the board for the current player
    int eval = evaluateBoard(board);
    if (eval != 0) {
        return eval;
    }

    // Iterate over all possible moves
    int bestScore = maximizingPlayer ? INT_MIN : INT_MAX;
    int bestMove = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == EMPTY) {
                // Make the move
                board[i][j] = maximizingPlayer ? PLAYER1 : PLAYER2;

                // Recursively find the best move for the other player
                int score = findBestMove(board, depth + 1, alpha, beta, !maximizingPlayer);

                // Undo the move
                board[i][j] = EMPTY;

                // Update the best score and move
                if (maximizingPlayer) {
                    if (score > bestScore) {
                        bestScore = score;
                        bestMove = i * BOARD_SIZE + j;
                    }
                    alpha = fmax(alpha, bestScore);
                    if (beta <= alpha) {
                        break;
                    }
                } else {
                    if (score < bestScore) {
                        bestScore = score;
                        bestMove = i * BOARD_SIZE + j;
                    }
                    beta = fmin(beta, bestScore);
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }
    }

    return bestMove;
}

// Function to play the game
void playGame() {
    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Get the first player's move
    int player = 1;
    while (1) {
        // Print the game board
        printf("\n");
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Get the player's move
        int move;
        if (player == 1) {
            printf("Player 1, enter your move (row, column): ");
            scanf("%d %d", &move, &move);
            move--;
        } else {
            // Get the AI's move
            move = findBestMove(board, 0, INT_MIN, INT_MAX, 0);
        }

        // Check if the move is valid
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player == 1 ? PLAYER1 : PLAYER2;

        // Check if the game is over
        int gameOver = isGameOver(board);
        if (gameOver != 0) {
            // Print the game board
            printf("\n");
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    printf("%c", board[i][j]);
                }
                printf("\n");
            }

            // Print the winner
            if (gameOver == 10) {
                printf("Player 1 wins!\n");
            } else if (gameOver == -10) {
                printf("Player 2 wins!\n");
            } else {
                printf("Tie!\n");
            }

            break;
        }

        // Switch players
        player = 3 - player;
    }
}

int main() {
    playGame();

    return 0;
}