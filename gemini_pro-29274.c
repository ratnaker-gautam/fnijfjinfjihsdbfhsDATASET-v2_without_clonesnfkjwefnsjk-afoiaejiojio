//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Board dimensions
#define BOARD_SIZE 3

// Player marks
#define PLAYER_MARK 'X'
#define AI_MARK 'O'

// Game states
#define GAME_NOT_OVER -1
#define GAME_DRAW 0
#define PLAYER_WON 1
#define AI_WON 2

// Board representation
char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void clearBoard();
void printBoard();
bool isGameOver();
int checkWin(char mark);
void makeAIMove();
int minimax(char mark, int depth, bool isMax);
int evaluateBoard();
int minimaxMove(char mark);
void playGame();

int main() {
    // Welcome the players
    printf("Welcome to Tic Tac Toe!\n");

    // Initialize the game
    clearBoard();

    // Play the game
    playGame();

    return 0;
}

// Clear the board
void clearBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Print the board
void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("  ");
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Check if the game is over
bool isGameOver() {
    // Check if there are any empty cells
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }

    // Check if there is a win
    if (checkWin(PLAYER_MARK)) {
        return true;
    } else if (checkWin(AI_MARK)) {
        return true;
    } else {
        return true;
    }
}

// Check if the given mark has won
int checkWin(char mark) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == mark && board[1][j] == mark && board[2][j] == mark) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return true;
    }
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
        return true;
    }

    return false;
}

// Make a move for the AI
void makeAIMove() {
    int bestMove = minimaxMove(AI_MARK);

    int row = bestMove / BOARD_SIZE;
    int col = bestMove % BOARD_SIZE;

    board[row][col] = AI_MARK;
}

// Use the minimax algorithm to find the best move for the AI
int minimax(char mark, int depth, bool isMax) {
    // Check if the game is over
    int result = evaluateBoard();
    if (result != GAME_NOT_OVER) {
        return result;
    }

    // Initialize the best score
    int bestScore = (isMax) ? -1000 : 1000;

    // Consider all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = mark;

                // Recursively call minimax to find the best score for the opponent
                int score = minimax(mark, depth + 1, !isMax);

                // Update the best score
                if (isMax) {
                    bestScore = fmax(bestScore, score);
                } else {
                    bestScore = fmin(bestScore, score);
                }

                // Undo the move
                board[i][j] = ' ';
            }
        }
    }

    return bestScore;
}

// Evaluate the board and return the score
int evaluateBoard() {
    // Check if the player has won
    if (checkWin(PLAYER_MARK)) {
        return PLAYER_WON;
    }

    // Check if the AI has won
    if (checkWin(AI_MARK)) {
        return AI_WON;
    }

    // Check if the game is a draw
    if (isGameOver()) {
        return GAME_DRAW;
    }

    // Return a score based on the number of moves made
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_MARK) {
                score++;
            } else if (board[i][j] == AI_MARK) {
                score--;
            }
        }
    }

    return score;
}

// Find the best move for the AI using the minimax algorithm
int minimaxMove(char mark) {
    // Initialize the best move
    int bestMove = -1;

    // Initialize the best score
    int bestScore = (mark == AI_MARK) ? -1000 : 1000;

    // Consider all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = mark;

                // Recursively call minimax to find the best score for the opponent
                int score = minimax(mark, 0, !mark);

                // Update the best score and move
                if (mark == AI_MARK) {
                    if (score > bestScore) {
                        bestScore = score;
                        bestMove = i * BOARD_SIZE + j;
                    }
                } else {
                    if (score < bestScore) {
                        bestScore = score;
                        bestMove = i * BOARD_SIZE + j;
                    }
                }

                // Undo the move
                board[i][j] = ' ';
            }
        }
    }

    return bestMove;
}

// Play the game
void playGame() {
    // Player's turn
    while (!isGameOver()) {
        // Print the board
        printBoard();

        // Get the player's move
        int row, col;
        printf("Enter your move (row, col): ");
        scanf("%d %d", &row, &col);

        // Make the move
        board[row - 1][col - 1] = PLAYER_MARK;

        // Check if the game is over
        if (isGameOver()) {
            break;
        }

        // AI's turn
        makeAIMove();
    }

    // Print the final board
    printBoard();

    // Announce the winner
    int result = evaluateBoard();
    if (result == PLAYER_WON) {
        printf("Player wins!\n");
    } else if (result == AI_WON) {
        printf("AI wins!\n");
    } else {
        printf("Draw!\n");
    }
}