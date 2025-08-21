//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int makeMove(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player);
int isValidMove(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player);
int isGameOver(char board[SIZE][SIZE]);
void getInput(int *fromX, int *fromY, int *toX, int *toY);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int fromX, fromY, toX, toY;
    char currentPlayer = PLAYER1;

    while (!isGameOver(board)) {
        printBoard(board);
        printf("Player %c, enter your move (fromX fromY toX toY): ", currentPlayer);
        getInput(&fromX, &fromY, &toX, &toY);

        if (makeMove(board, fromX, fromY, toX, toY, currentPlayer)) {
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch Player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printBoard(board);
    printf("Game Over! Player %c wins!\n", (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1);
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                board[i][j] = PLAYER1;
            } else if ((i + j) % 2 != 0 && i > 4) {
                board[i][j] = PLAYER2;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("  A B C D E F G H\n");  // column labels
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);  // row labels
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int makeMove(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player) {
    if (isValidMove(board, fromX, fromY, toX, toY, player)) {
        board[toX][toY] = player;
        board[fromX][fromY] = EMPTY;
        return 1;
    }
    return 0;
}

int isValidMove(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player) {
    if (fromX < 0 || fromX >= SIZE || fromY < 0 || fromY >= SIZE || 
        toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE) {
        return 0;
    }
    
    if (board[fromX][fromY] != player || board[toX][toY] != EMPTY) {
        return 0;
    }

    int deltaX = toX - fromX;
    int deltaY = toY - fromY;
    
    if (deltaX == 1 && (deltaY == 1 || deltaY == -1)) {
        return 1;  // Regular move
    } else if (deltaX == 2 && (deltaY == 2 || deltaY == -2)) {
        // Check for capturing
        if (board[fromX + 1][fromY + (deltaY > 0 ? 1 : -1)] != EMPTY && 
            board[fromX + 1][fromY + (deltaY > 0 ? 1 : -1)] != player) {
            return 1; // Capture move
        }
    }
    return 0; // Invalid move
}

int isGameOver(char board[SIZE][SIZE]) {
    int player1Count = 0, player2Count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1Count++;
            if (board[i][j] == PLAYER2) player2Count++;
        }
    }
    return player1Count == 0 || player2Count == 0;
}

void getInput(int *fromX, int *fromY, int *toX, int *toY) {
    char fromCol, toCol;
    int fromRow, toRow;
    scanf(" %c%d %c%d", &fromCol, &fromRow, &toCol, &toRow);
    
    *fromX = fromRow - 1;
    *fromY = fromCol - 'A';
    *toX = toRow - 1;
    *toY = toCol - 'A';
}