//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
const char PLAYER = 'X';
const char AI = 'O';

void initializeBoard();
void printBoard();
bool isWinning(char symbol);
bool isDraw();
bool isValidMove(int row, int col);
void playerMove();
void aiMove();
int minimax(int depth, bool isAI);
int findBestMove();

int main() {
    initializeBoard();
    printf("Welcome to Tic Tac Toe!\n");
    printf("You are X, and the AI is O.\n");

    while (true) {
        printBoard();
        
        playerMove();
        if (isWinning(PLAYER)) {
            printBoard();
            printf("Congratulations! You have won!\n");
            break;
        }
        if (isDraw()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        aiMove();
        if (isWinning(AI)) {
            printBoard();
            printf("The AI has won! Better luck next time.\n");
            break;
        }
        if (isDraw()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard() {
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

bool isWinning(char symbol) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) || 
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }
    if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) || 
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)) {
        return true;
    }
    return false;
}

bool isDraw() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ') return false;
    return true;
}

bool isValidMove(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ';
}

void playerMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (isValidMove(row, col)) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

void aiMove() {
    int move = findBestMove();
    board[move / SIZE][move % SIZE] = AI;
    printf("AI places O at position (%d, %d)\n", move / SIZE, move % SIZE);
}

int minimax(int depth, bool isAI) {
    if (isWinning(AI)) return 10 - depth;
    if (isWinning(PLAYER)) return depth - 10;
    if (isDraw()) return 0;

    int bestScore = isAI ? -1000 : 1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = isAI ? AI : PLAYER;
                int score = minimax(depth + 1, !isAI);
                board[i][j] = ' ';
                bestScore = isAI ? (score > bestScore ? score : bestScore) : (score < bestScore ? score : bestScore);
            }
        }
    }
    return bestScore;
}

int findBestMove() {
    int bestScore = -1000;
    int move = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = AI;
                int score = minimax(0, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    move = i * SIZE + j;
                }
            }
        }
    }
    return move;
}