//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

void printBoard(char board[SIZE][SIZE]);
bool isBoardFull(char board[SIZE][SIZE]);
bool checkWin(char board[SIZE][SIZE], char player);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing);
int getBestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (!isBoardFull(board)) {
        playerMove(board);
        if (checkWin(board, PLAYER_X)) {
            printBoard(board);
            printf("You win!\n");
            return 0;
        }
        if (isBoardFull(board)) {
            break;
        }

        aiMove(board);
        printBoard(board);
        if (checkWin(board, PLAYER_O)) {
            printf("AI wins!\n");
            return 0;
        }
    }

    printBoard(board);
    printf("It's a draw!\n");
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int j = 0; j < SIZE - 1; j++)
                printf("---+");
            printf("---\n");
        }
    }
}

bool isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return false;
    return true;
}

bool checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;
    
    return false;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column) (0-2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER_X;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int move = getBestMove(board);
    if (move != -1) {
        board[move / SIZE][move % SIZE] = PLAYER_O;
    }
}

int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    if (checkWin(board, PLAYER_O)) return 10 - depth;
    if (checkWin(board, PLAYER_X)) return depth - 10;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    int score = minimax(board, depth + 1, false);
                    board[i][j] = EMPTY;
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X;
                    int score = minimax(board, depth + 1, true);
                    board[i][j] = EMPTY;
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int getBestMove(char board[SIZE][SIZE]) {
    int bestMove = -1;
    int bestScore = -1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O;
                int score = minimax(board, 0, false);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i * SIZE + j;
                }
            }
        }
    }
    return bestMove;
}