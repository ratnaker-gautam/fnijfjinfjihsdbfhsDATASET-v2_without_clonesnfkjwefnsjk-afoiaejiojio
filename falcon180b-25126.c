//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define BOARD_EMPTY '.'
#define BOARD_BLACK 'B'
#define BOARD_WHITE 'W'
#define BOARD_INVALID 'X'

char board[BOARD_SIZE][BOARD_SIZE];
char turn;
int moves;

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = BOARD_EMPTY;
        }
    }
    turn = BOARD_BLACK;
    moves = 0;
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (board[fromRow][fromCol] == BOARD_EMPTY) {
        return 0;
    }
    if (board[toRow][toCol]!= BOARD_EMPTY) {
        return 0;
    }
    if ((toRow - fromRow)!= 0 && (toCol - fromCol)!= 0) {
        return 0;
    }
    if ((toRow - fromRow) == 0 && (toCol - fromCol) == 0) {
        return 0;
    }
    return 1;
}

int isCheck(int row, int col) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        if (board[row][col] == BOARD_BLACK) {
            return 1;
        }
    }
    return 0;
}

int isCheckmate(int row, int col) {
    if (isCheck(row, col)) {
        return 1;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (isValidMove(row, col, i, j)) {
                board[i][j] = turn;
                if (!isCheckmate(i, j)) {
                    board[i][j] = BOARD_EMPTY;
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    initBoard();
    while (1) {
        printBoard();
        int choice;
        printf("Enter your move (row col): ");
        scanf("%d %d", &choice, &choice);
        if (choice < 0 || choice >= BOARD_SIZE) {
            printf("Invalid move\n");
            continue;
        }
        int row = (turn == BOARD_BLACK)? 0 : 6;
        int col = choice;
        if (!isValidMove(row, col, row, col)) {
            printf("Invalid move\n");
            continue;
        }
        board[row][col] = turn;
        turn = (turn == BOARD_BLACK)? BOARD_WHITE : BOARD_BLACK;
        if (isCheckmate(row, col)) {
            printf("Checkmate! Game over.\n");
            break;
        }
        moves++;
    }
    return 0;
}