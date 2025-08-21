//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void initializeBoard(char board[3][3]);
void printBoard(char board[3][3]);
int checkWin(char board[3][3], char player);
int getAvailableMoves(char board[3][3], int available[9]);
void aiMove(char board[3][3]);
void playerMove(char board[3][3]);
int isBoardFull(char board[3][3]);

int main() {
    char board[3][3];
    int gameOver = 0;
    
    initializeBoard(board);
    
    while (!gameOver) {
        printBoard(board);
        playerMove(board);
        if (checkWin(board, PLAYER)) {
            printBoard(board);
            printf("Player wins!\n");
            gameOver = 1;
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            gameOver = 1;
            break;
        }

        aiMove(board);
        if (checkWin(board, AI)) {
            printBoard(board);
            printf("AI wins!\n");
            gameOver = 1;
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            gameOver = 1;
            break;
        }
    }
    return 0;
}

void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

void printBoard(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            printf(" %c ", board[i][j]);
        printf("\n");
    }
    printf("\n");
}

int checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;
    return 0;
}

int getAvailableMoves(char board[3][3], int available[9]) {
    int count = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                available[count] = i * 3 + j;
                count++;
            }
        }
    return count;
}

void aiMove(char board[3][3]) {
    int available[9];
    int count = getAvailableMoves(board, available);
    if (count == 0) return;

    // Invasive strategy: Choose a random available position
    int moveIndex = rand() % count;
    board[available[moveIndex] / 3][available[moveIndex] % 3] = AI;
    printf("AI places %c at position %d\n", AI, available[moveIndex]);
}

void playerMove(char board[3][3]) {
    int row, col;
    while (1) {
        printf("Enter your move (row, col): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int isBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}