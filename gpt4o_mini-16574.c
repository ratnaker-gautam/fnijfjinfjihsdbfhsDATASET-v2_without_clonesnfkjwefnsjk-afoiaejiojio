//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'R'; // Red pieces
            } else if (i > 4) {
                board[i][j] = 'B'; // Black pieces
            } else {
                board[i][j] = ' ';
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

int isValidMove(char board[SIZE][SIZE], int sr, int sc, int dr, int dc, char player) {
    if (dr < 0 || dr >= SIZE || dc < 0 || dc >= SIZE || board[dr][dc] != ' ') {
        return 0; // Out of bounds or destination not empty
    }

    int direction = (player == 'R') ? 1 : -1;
    if (dr == sr + direction && abs(dc - sc) == 1) {
        return 1; // Simple move
    }
    if (dr == sr + 2 * direction && abs(dc - sc) == 2 && board[sr + direction][(sc + dc) / 2] != ' ' &&
        board[sr + direction][(sc + dc) / 2] != player) {
        return 2; // Capture
    }

    return 0; // Invalid move
}

void makeMove(char board[SIZE][SIZE], int sr, int sc, int dr, int dc, char player) {
    board[dr][dc] = player;  // Move the piece
    board[sr][sc] = ' ';      // Clear the source
    if (abs(dr - sr) == 2) { // If a capture occurred
        int mid_row = (sr + dr) / 2;
        int mid_col = (sc + dc) / 2;
        board[mid_row][mid_col] = ' '; // Remove the captured piece
    }
}

int checkWin(char board[SIZE][SIZE]) {
    int redCount = 0, blackCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'R') redCount++;
            if (board[i][j] == 'B') blackCount++;
        }
    }
    return redCount == 0 ? 1 : (blackCount == 0 ? -1 : 0);
}

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = 'R';
    char input[5];
    
    initializeBoard(board);
    
    while (1) {
        printBoard(board);
        printf("Player %c's turn. Enter your move (e.g., A3 B4): ", currentPlayer);
        fgets(input, 5, stdin);
        
        int startRow = input[1] - '1';
        int startCol = input[0] - 'A';
        int destRow = input[4] - '1';
        int destCol = input[3] - 'A';
        
        if (isValidMove(board, startRow, startCol, destRow, destCol, currentPlayer)) {
            makeMove(board, startRow, startCol, destRow, destCol, currentPlayer);
            if (checkWin(board) != 0) break; // Check for win
            currentPlayer = (currentPlayer == 'R') ? 'B' : 'R'; // Switch players
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printBoard(board);
    printf("Game over! Player %c wins!\n", (currentPlayer == 'R') ? 'B' : 'R');
    return 0;
}