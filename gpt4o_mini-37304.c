//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

char board[SIZE][SIZE];

void initializeBoard();
void printBoard();
int checkWinner();
int isBoardFull();
void playerMove();
void aiMove();
int minimax(int depth, int isMaximizing);
int getBestMove();
void explainThoughtProcess(int depth, int score);

int main() {
    int winner = 0;

    printf("Welcome to the Tic Tac Toe Challenge, dear Watson!\n");
    initializeBoard();
    
    while (winner == 0 && !isBoardFull()) {
        printBoard();
        playerMove();
        winner = checkWinner();

        if (winner != 0 || isBoardFull()) {
            break;
        }

        aiMove();
        winner = checkWinner();
    }

    printBoard();
    
    if (winner == PLAYER) {
        printf("Congratulations, Watson! You have bested the AI this time.\n");
    } else if (winner == AI) {
        printf("Alas, Watson, the game is lost. The AI has outsmarted you.\n");
    } else {
        printf("A tie, a brilliant display of strategy from both!\n");
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    printf("\nCurrent Board:\n");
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

int checkWinner() {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return board[0][i];
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return board[0][2];
    }
    return 0;
}

int isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}

void playerMove() {
    int row, col;
    printf("Watson, choose your move (row and column between 1 and 3): ");
    scanf("%d %d", &row, &col);
    row--;
    col--;
    
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
        printf("Invalid move! Try again: ");
        scanf("%d %d", &row, &col);
        row--;
        col--;
    }
    
    board[row][col] = PLAYER;
}

void aiMove() {
    int bestMove = getBestMove();
    board[bestMove / SIZE][bestMove % SIZE] = AI;
    printf("The AI has made its move, Watson.\n");
}

int getBestMove() {
    int bestValue = -1000;
    int move = -1;

    for (int i = 0; i < SIZE * SIZE; i++) {
        int row = i / SIZE;
        int col = i % SIZE;
        
        if (board[row][col] == EMPTY) {
            board[row][col] = AI;
            int moveValue = minimax(0, 0);
            board[row][col] = EMPTY;
            if (moveValue > bestValue) {
                move = i;
                bestValue = moveValue;
            }
        }
    }
    
    return move;
}

int minimax(int depth, int isMaximizing) {
    int score = checkWinner();
    
    if (score == AI) return 10 - depth;
    if (score == PLAYER) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE * SIZE; i++) {
            int row = i / SIZE;
            int col = i % SIZE;
            if (board[row][col] == EMPTY) {
                board[row][col] = AI;
                bestValue = (bestValue > minimax(depth + 1, 0)) ? bestValue : minimax(depth + 1, 0);
                board[row][col] = EMPTY;
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE * SIZE; i++) {
            int row = i / SIZE;
            int col = i % SIZE;
            if (board[row][col] == EMPTY) {
                board[row][col] = PLAYER;
                bestValue = (bestValue < minimax(depth + 1, 1)) ? bestValue : minimax(depth + 1, 1);
                board[row][col] = EMPTY;
            }
        }
        return bestValue;
    }
}