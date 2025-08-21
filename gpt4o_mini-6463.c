//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int checkDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int bestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int gameState = 0; // 0 = ongoing, 1 = player wins, 2 = AI wins, 3 = draw

    initializeBoard(board);
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (gameState == 0) {
        playerMove(board);
        gameState = checkWin(board);
        if (gameState != 0) break;

        aiMove(board);
        gameState = checkWin(board);
        printBoard(board);
    }

    // Determine and print result
    if (gameState == 1) {
        printf("Congratulations! You win!\n");
    } else if (gameState == 2) {
        printf("AI wins! Better luck next time!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

// Initialize the Tic Tac Toe board
void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Print the current state of the board
void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

// Check if there is a winner
int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return (board[i][0] == 'X') ? 1 : 2; // Player or AI wins
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            return (board[0][i] == 'X') ? 1 : 2; // Player or AI wins
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return (board[0][0] == 'X') ? 1 : 2; // Player or AI wins
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return (board[0][2] == 'X') ? 1 : 2; // Player or AI wins
    }

    // Check for draw
    if (checkDraw(board)) {
        return 3; // It's a draw
    }

    return 0; // Game ongoing
}

// Check if the board is full (draw)
int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0; // Still empty space, not a draw
            }
        }
    }
    return 1; // Draw
}

// Get player's move
void playerMove(char board[SIZE][SIZE]) {
    int row, col;

    while (1) {
        printf("Enter your move (row and column 0-2): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X'; // Mark player's move
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

// AI's move
void aiMove(char board[SIZE][SIZE]) {
    int move = bestMove(board);
    if (move != -1) {
        board[move / SIZE][move % SIZE] = 'O'; // Mark AI's move
    }
}

// Minimax algorithm to find the best move
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWin(board);
    if (score == 1) return -10 + depth; // Player wins
    if (score == 2) return 10 - depth;  // AI wins
    if (score == 3) return 0; // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O'; // AI's move
                    int currScore = minimax(board, depth + 1, 0);
                    board[i][j] = ' '; // Undo move
                    bestScore = (currScore > bestScore) ? currScore : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X'; // Player's move
                    int currScore = minimax(board, depth + 1, 1);
                    board[i][j] = ' '; // Undo move
                    bestScore = (currScore < bestScore) ? currScore : bestScore;
                }
            }
        }
        return bestScore;
    }
}

// Determine the best move for the AI
int bestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int move = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O'; // Attempt this move
                int moveValue = minimax(board, 0, 0);
                board[i][j] = ' '; // Undo move
                if (moveValue > bestValue) {
                    move = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return move;
}