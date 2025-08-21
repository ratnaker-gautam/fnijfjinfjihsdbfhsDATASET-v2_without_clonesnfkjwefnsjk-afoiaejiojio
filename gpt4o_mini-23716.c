//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'
#define SIZE 8

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board[i][j] = PLAYER2;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player) {
    if (toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE) return 0;
    if (board[toX][toY] != EMPTY) return 0;

    int direction = (player == PLAYER1) ? 1 : -1;

    if (fromX + direction == toX && (fromY - 1 == toY || fromY + 1 == toY)) {
        return 1; // Normal move
    }

    if (fromX + 2 * direction == toX && (fromY - 2 == toY || fromY + 2 == toY)) {
        int midX = fromX + direction;
        int midY = (fromY + toY) / 2;
        if (board[midX][midY] != EMPTY && board[midX][midY] != player) {
            return 2; // Jump move
        }
    }

    return 0; // Invalid move
}

void makeMove(char board[SIZE][SIZE], int fromX, int fromY, int toX, int toY, char player) {
    board[toX][toY] = player;
    board[fromX][fromY] = EMPTY;

    if (isMoveValid(board, fromX, fromY, toX, toY, player) == 2) {
        int midX = (fromX + toX) / 2;
        int midY = (fromY + toY) / 2;
        board[midX][midY] = EMPTY; // Remove the jumped piece
    }
}

int checkWin(char board[SIZE][SIZE]) {
    int player1Count = 0, player2Count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1Count++;
            if (board[i][j] == PLAYER2) player2Count++;
        }
    }
    if (player1Count == 0) return 2; // Player 2 wins
    if (player2Count == 0) return 1; // Player 1 wins

    return 0; // No winner yet
}

void getMove(char *letter, int *number) {
    char input[3];
    printf("Enter your move (e.g., A3 B4): ");
    fgets(input, sizeof(input), stdin);
    *letter = input[0];
    *number = input[1] - '0' - 1; // Convert to 0-based index
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int currentPlayer = 1; // Player 1 starts
    char currentChar = PLAYER1;

    while (1) {
        printBoard(board);
        char fromLetter, toLetter;
        int fromNumber, toNumber;
        getMove(&fromLetter, &fromNumber);
        
        getMove(&toLetter, &toNumber);

        int fromX = fromNumber;
        int fromY = fromLetter - 'A';
        int toX = toNumber;
        int toY = toLetter - 'A';

        if (!isMoveValid(board, fromX, fromY, toX, toY, currentChar)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        makeMove(board, fromX, fromY, toX, toY, currentChar);

        int winner = checkWin(board);
        if (winner == 1) {
            printf("Player 1 wins!\n");
            break;
        } else if (winner == 2) {
            printf("Player 2 wins!\n");
            break;
        }

        currentPlayer = 3 - currentPlayer; // Switch player between 1 and 2
        currentChar = (currentPlayer == 1) ? PLAYER1 : PLAYER2;
    }

    return 0;
}