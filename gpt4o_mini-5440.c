//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: complete
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define SIZE 8

// Representing the chess board
char board[SIZE][SIZE];

// Initialize the chess board
void initializeBoard() {
    const char* pieces = "rnbqkbnrpppppppp                                PPPPPPPP RNBQKBNR";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = pieces[i * SIZE + j];
        }
    }
}

// Print the current state of the chess board
void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if the move is within bounds
bool isValidMove(int startX, int startY, int endX, int endY) {
    return (startX >= 0 && startX < SIZE && startY >= 0 && startY < SIZE &&
            endX >= 0 && endX < SIZE && endY >= 0 && endY < SIZE);
}

// Basic evaluation function for the current board state
int evaluateBoard() {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char piece = board[i][j];
            if (piece >= 'A' && piece <= 'Z') {
                score += (piece == 'P') ? 1 : (piece == 'N') ? 3 : (piece == 'B') ? 3 : 
                         (piece == 'R') ? 5 : (piece == 'Q') ? 9 : 0; // White pieces
            } else if (piece >= 'a' && piece <= 'z') {
                score -= (piece == 'p') ? 1 : (piece == 'n') ? 3 : (piece == 'b') ? 3 : 
                         (piece == 'r') ? 5 : (piece == 'q') ? 9 : 0; // Black pieces
            }
        }
    }
    return score;
}

// Minimax algorithm to calculate the best move
int minimax(int depth, bool isMaximizing) {
    if (depth == 0) 
        return evaluateBoard();

    int bestScore = isMaximizing ? INT_MIN : INT_MAX;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((isMaximizing && board[i][j] >= 'A' && board[i][j] <= 'Z') ||
                (!isMaximizing && board[i][j] >= 'a' && board[i][j] <= 'z')) {
                char piece = board[i][j];
                // Try moving the piece to all possible squares
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(i, j, x, y) &&
                            (board[x][y] == ' ' || (isMaximizing && board[x][y] >= 'a' && board[x][y] <= 'z') || 
                             (!isMaximizing && board[x][y] >= 'A' && board[x][y] <= 'Z'))) {
                             // Save current state
                            char temp = board[x][y];
                            board[x][y] = piece;
                            board[i][j] = ' ';

                            int score = minimax(depth - 1, !isMaximizing);

                            // Undo the move
                            board[i][j] = piece;
                            board[x][y] = temp;

                            if (isMaximizing)
                                bestScore = (score > bestScore) ? score : bestScore;
                            else
                                bestScore = (score < bestScore) ? score : bestScore;
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}

// Find and execute the best move for the AI
void makeBestMove() {
    int bestValue = INT_MIN;
    int bestMoveStartX = -1, bestMoveStartY = -1;
    int bestMoveEndX = -1, bestMoveEndY = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] >= 'A' && board[i][j] <= 'Z') { // AI plays white
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(i, j, x, y) && (board[x][y] == ' ' || board[x][y] >= 'a' && board[x][y] <= 'z')) {
                            // Save current state
                            char temp = board[x][y];
                            board[x][y] = board[i][j];
                            board[i][j] = ' ';

                            int moveValue = minimax(3, false);

                            // Undo the move
                            board[i][j] = board[x][y];
                            board[x][y] = temp;

                            if (moveValue > bestValue) {
                                bestValue = moveValue;
                                bestMoveStartX = i;
                                bestMoveStartY = j;
                                bestMoveEndX = x;
                                bestMoveEndY = y;
                            }
                        }
                    }
                }
            }
        }
    }

    // Make the best move if found
    if (bestMoveStartX != -1) {
        board[bestMoveEndX][bestMoveEndY] = board[bestMoveStartX][bestMoveStartY];
        board[bestMoveStartX][bestMoveStartY] = ' ';
    }
}

int main() {
    initializeBoard();
    while (true) {
        printBoard();
        printf("Enter your move (e.g. e2e4): ");
        char move[5];
        scanf("%s", move);
        
        int startX = 8 - (move[1] - '0');
        int startY = move[0] - 'a';
        int endX = 8 - (move[3] - '0');
        int endY = move[2] - 'a';

        // Validate and make the user's move
        if (isValidMove(startX, startY, endX, endY) && 
            (board[startX][startY] >= 'a' && board[startX][startY] <= 'z')) {
            board[endX][endY] = board[startX][startY];
            board[startX][startY] = ' ';
            printf("\nYour move was successful.\n");
            makeBestMove();
        } else {
            printf("\nInvalid move, try again.\n");
        }
    }
    return 0;
}