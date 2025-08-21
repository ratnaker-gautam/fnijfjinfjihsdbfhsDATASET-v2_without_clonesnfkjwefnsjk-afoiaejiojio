//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

// Function Prototypes
void initializeBoard();
void printBoard();
int checkWinner();
int minimax(int depth, int isMaximizing);
void aiMove();
int isMovesLeft();
int evaluate();
void makeMove(int row, int col, char mark);
void undoMove(int row, int col);

int main() {
    int row, col;
    initializeBoard();
    printBoard();

    while (1) {
        // Player move
        printf("Enter your move (row and column): ");
        scanf("%d%d", &row, &col);

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') {
            printf("Invalid move! Try again.\n");
            continue;
        }

        makeMove(row, col, player);
        printBoard();

        if (checkWinner() == 1) {
            printf("You win!\n");
            break;
        }
        if (!isMovesLeft()) {
            printf("It's a draw!\n");
            break;
        }

        // AI move
        aiMove();
        printBoard();

        if (checkWinner() == -1) {
            printf("AI wins!\n");
            break;
        }
        if (!isMovesLeft()) {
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
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c | ", board[i][j]);
        }
        printf("\n---------\n");
    }
}

int checkWinner() {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return (board[i][0] == player) ? 1 : -1;

        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
            return (board[0][i] == player) ? 1 : -1;
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') 
        return (board[0][0] == player) ? 1 : -1;

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return (board[0][2] == player) ? 1 : -1;

    return 0;
}

int isMovesLeft() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return 1;
    return 0;
}

void makeMove(int row, int col, char mark) {
    board[row][col] = mark;
}

void undoMove(int row, int col) {
    board[row][col] = ' ';
}

int evaluate() {
    int score = checkWinner();
    if (score == 1) return +10;
    if (score == -1) return -10;
    return 0;
}

int minimax(int depth, int isMaximizing) {
    int score = evaluate();
    if (score != 0) return score;

    if (!isMovesLeft()) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    makeMove(i, j, ai);
                    best = best > minimax(depth + 1, 0) ? best : minimax(depth + 1, 0);
                    undoMove(i, j);
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    makeMove(i, j, player);
                    best = best < minimax(depth + 1, 1) ? best : minimax(depth + 1, 1);
                    undoMove(i, j);
                }
            }
        }
        return best;
    }
}

void aiMove() {
    int bestVal = -1000;
    int bestMoveRow = -1, bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                makeMove(i, j, ai);
                int moveVal = minimax(0, 0);
                undoMove(i, j);

                if (moveVal > bestVal) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }

    makeMove(bestMoveRow, bestMoveCol, ai);
    printf("AI played at (%d, %d)\n", bestMoveRow, bestMoveCol);
}