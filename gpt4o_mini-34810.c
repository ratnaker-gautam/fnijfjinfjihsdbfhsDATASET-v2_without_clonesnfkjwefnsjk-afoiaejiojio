//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int makeMove(int fromRow, int fromCol, int toRow, int toCol, char player);
int isValidMove(int fromRow, int fromCol, int toRow, int toCol, char player);
int isGameOver();
void switchPlayer(char* player);

int main() {
    initializeBoard();
    printBoard();

    char currentPlayer = PLAYER1;
    while (!isGameOver()) {
        int fromRow, fromCol, toRow, toCol;
        
        printf("Player %c, enter your move (fromRow fromCol toRow toCol): ", currentPlayer);
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (makeMove(fromRow, fromCol, toRow, toCol, currentPlayer)) {
            printBoard();
            switchPlayer(&currentPlayer);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    printf("Game over! Player %c wins!\n", (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1);
    return 0;
}

void initializeBoard() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if ((row + col) % 2 == 1) {
                if (row < 3) {
                    board[row][col] = PLAYER1; // Player 1 pieces
                } else if (row > 4) {
                    board[row][col] = PLAYER2; // Player 2 pieces
                } else {
                    board[row][col] = EMPTY;
                }
            } else {
                board[row][col] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("\n  A B C D E F G H\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d ", row + 1);
        for (int col = 0; col < SIZE; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
}

int makeMove(int fromRow, int fromCol, int toRow, int toCol, char player) {
    if (isValidMove(fromRow - 1, fromCol - 1, toRow - 1, toCol - 1, player)) {
        board[toRow - 1][toCol - 1] = player;
        board[fromRow - 1][fromCol - 1] = EMPTY;
        return 1;
    }
    return 0;
}

int isValidMove(int fromRow, int fromCol, int toRow, int toCol, char player) {
    if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE ||
        toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return 0;
    }

    if (board[fromRow][fromCol] != player || board[toRow][toCol] != EMPTY) {
        return 0;
    }

    int direction = (player == PLAYER1) ? 1 : -1;
    if (toRow - fromRow == direction && abs(toCol - fromCol) == 1) {
        return 1; // Normal move
    }
    if (toRow - fromRow == 2 * direction && abs(toCol - fromCol) == 2) {
        int middleRow = (fromRow + toRow) / 2;
        int middleCol = (fromCol + toCol) / 2;
        if (board[middleRow][middleCol] != EMPTY && board[middleRow][middleCol] != player) {
            return 1; // Capture move
        }
    }
    return 0;
}

int isGameOver() {
    int player1Count = 0, player2Count = 0;
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == PLAYER1) {
                player1Count++;
            }
            if (board[row][col] == PLAYER2) {
                player2Count++;
            }
        }
    }
    return player1Count == 0 || player2Count == 0;
}

void switchPlayer(char* player) {
    *player = (*player == PLAYER1) ? PLAYER2 : PLAYER1;
}