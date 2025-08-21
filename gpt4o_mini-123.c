//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';
char current_marker;

// Function declarations
void initializeBoard();
void printBoard();
bool isWinner(char mark);
bool isBoardFull();
void playerMove();
void aiMove();
int minimax(int depth, bool isMaximizing);
int findBestMove();

int main() {
    initializeBoard();
    printf("Welcome to the Magical Tic Tac Toe!\n");
    
    while (true) {
        printBoard();
        playerMove();
        if (isWinner(player)) {
            printBoard();
            printf("You win! Hooray!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie! What a splendid game!\n");
            break;
        }
        
        aiMove();
        if (isWinner(ai)) {
            printBoard();
            printf("Oh no! The AI triumphed! Better luck next time!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie! What a splendid game!\n");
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
    printf("\n");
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

bool isWinner(char mark) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return true;
    }
    return false;
}

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

void playerMove() {
    int x, y;
    while (true) {
        printf("Your turn! Enter row (0-2) and column (0-2): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == ' ') {
            board[x][y] = player;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove() {
    int bestMove = findBestMove();
    board[bestMove / SIZE][bestMove % SIZE] = ai;
    printf("AI has made its move on position (%d, %d).\n", bestMove / SIZE, bestMove % SIZE);
}

int minimax(int depth, bool isMaximizing) {
    if (isWinner(ai)) return 10 - depth;
    if (isWinner(player)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, false);
                    board[i][j] = ' ';
                    if (score > bestScore) bestScore = score;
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
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

int findBestMove() {
    int bestValue = -1000;
    int bestMove = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int moveValue = minimax(0, false);
                board[i][j] = ' ';
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}