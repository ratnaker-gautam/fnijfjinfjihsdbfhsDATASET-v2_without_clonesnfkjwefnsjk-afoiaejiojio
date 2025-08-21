//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

// Function prototypes
void initializeBoard();
void printBoard();
bool isBoardFull();
bool checkWin(char symbol);
void playerMove();
void aiMove();
int minimax(int depth, bool isMaximizing);
int getBestMove();

int main() {
    // An introductory address
    printf("Welcome to the Tic Tac Toe game, my dear Watson!\n");
    printf("You will play as 'X' and I will be your adversary as 'O'.\n\n");
    
    // Initialize the board
    initializeBoard();
    
    while (true) {
        printBoard();
        playerMove();
        if (checkWin(player)) {
            printBoard();
            printf("Congratulations, you have outsmarted me, Watson!\n");
            break;
        }
        
        if (isBoardFull()) {
            printBoard();
            printf("A draw, how intriguing!\n");
            break;
        }
        
        aiMove();
        if (checkWin(ai)) {
            printBoard();
            printf("I have won this round, dear Watson!\n");
            break;
        }
        
        if (isBoardFull()) {
            printBoard();
            printf("A draw, the game ends in a stalemate!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard() {
    printf("Current board state:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

bool checkWin(char symbol) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)) {
        return true;
    }
    return false;
}

void playerMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move, try again!\n");
        }
    }
}

void aiMove() {
    int bestMove = getBestMove();
    board[bestMove / SIZE][bestMove % SIZE] = ai;
}

int minimax(int depth, bool isMaximizing) {
    if (checkWin(ai)) return 10 - depth;
    if (checkWin(player)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, false);
                    board[i][j] = ' ';
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, true);
                    board[i][j] = ' ';
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int getBestMove() {
    int bestScore = -1000;
    int move = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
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