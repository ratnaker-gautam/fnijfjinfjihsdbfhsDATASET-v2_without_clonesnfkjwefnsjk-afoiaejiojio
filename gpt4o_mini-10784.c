//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 1
#define AI 2
#define EMPTY 0
#define SIZE 3

int board[SIZE][SIZE];

void initBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char ch = board[i][j] == PLAYER ? 'X' : (board[i][j] == AI ? 'O' : ' ');
            printf("%c ", ch);
        }
        printf("\n");
    }
    printf("\n");
}

int checkWin(int player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1; // Horizontal win
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1; // Vertical win
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1; // Diagonal win
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1; // Anti-diagonal win
    return 0;
}

int isFull() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

int minimax(int depth, int isAI) {
    if (checkWin(AI)) return 10 - depth; // AI wins
    if (checkWin(PLAYER)) return depth - 10; // Player wins
    if (isFull()) return 0; // Draw

    int bestScore = isAI ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = isAI ? AI : PLAYER;
                int score = minimax(depth + 1, !isAI);
                board[i][j] = EMPTY;
                bestScore = isAI ? (score > bestScore ? score : bestScore) : (score < bestScore ? score : bestScore);
            }
        }
    }
    return bestScore;
}

void aiTurn() {
    int bestMoveScore = -1000;
    int moveX = 0, moveY = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveScore = minimax(0, 0);
                board[i][j] = EMPTY;
                if (moveScore > bestMoveScore) {
                    bestMoveScore = moveScore;
                    moveX = i;
                    moveY = j;
                }
            }
        }
    }
    board[moveX][moveY] = AI;
}

void playerTurn() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column from 0 to 2): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == EMPTY) {
            board[x][y] = PLAYER;
            break;
        }
        printf("Invalid move! Try again.\n");
    }
}

int main() {
    initBoard();

    while (1) {
        printBoard();
        playerTurn();
        if (checkWin(PLAYER)) {
            printBoard();
            printf("You win!\n");
            break;
        }
        if (isFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        aiTurn();
        if (checkWin(AI)) {
            printBoard();
            printf("AI wins!\n");
            break;
        }
        if (isFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}