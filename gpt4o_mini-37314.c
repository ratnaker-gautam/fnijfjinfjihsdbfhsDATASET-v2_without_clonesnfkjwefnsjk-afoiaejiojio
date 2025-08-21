//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void printBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
void getPlayerMove(char board[SIZE][SIZE]);
void getAIMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int isMovesLeft(char board[SIZE][SIZE]);
int getScore(int winner);

int main() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    int winner = 0;
    while (winner == 0 && isMovesLeft(board)) {
        printBoard(board);
        getPlayerMove(board);
        winner = checkWinner(board);
        if (winner != 0 || !isMovesLeft(board)) break;
        
        getAIMove(board);
        winner = checkWinner(board);
    }

    printBoard(board);
    if (winner == PLAYER) {
        printf("Congratulations! You won!\n");
    } else if (winner == AI) {
        printf("AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }
    
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    system("clear"); // Clear the screen, works on Unix-based systems
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return board[0][i];
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];

    return 0; // No winner yet
}

void getPlayerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column from 0 to 2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void getAIMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI; // Make the move
                int score = minimax(board, 0, 0); // Minimax algorithm
                board[i][j] = EMPTY; // Undo the move
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = AI;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWinner(board);
    if (score == AI) return 10 - depth;
    if (score == PLAYER) return depth - 10;
    if (!isMovesLeft(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int currentScore = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore > bestScore) ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int currentScore = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore < bestScore) ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int isMovesLeft(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 1;
    return 0;
}