//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'b'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'r'; // Red pieces
                } else {
                    board[i][j] = '.';
                }
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard() {
    printf("   0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int endX, int endY, char player) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (board[endX][endY] != '.') return 0;
    int direction = (player == 'r') ? -1 : 1; // Red moves up, Black moves down
    if ((endX - startX == direction && abs(endY - startY) == 1) || 
        (endX - startX == 2 * direction && abs(endY - startY) == 2)) {
        // Check for jump
        if (endX - startX == 2 * direction) {
            int jumpedX = (startX + endX) / 2;
            int jumpedY = (startY + endY) / 2;
            if ((player == 'r' && board[jumpedX][jumpedY] != 'b') || 
                (player == 'b' && board[jumpedX][jumpedY] != 'r')) {
                return 0; // Invalid jump
            }
        }
        return 1;
    }
    return 0;
}

void makeMove(int startX, int startY, int endX, int endY) {
    char player = board[startX][startY];
    board[endX][endY] = player; // Move the piece
    board[startX][startY] = '.'; // Remove the piece from the old position

    // Check for jump
    if (abs(endX - startX) == 2) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        board[jumpedX][jumpedY] = '.'; // Capture the opponent's piece
    }
}

int main() {
    initializeBoard();
    printBoard();

    int currentPlayer = 0; // 0 for Red, 1 for Black
    char players[2] = {'r', 'b'};
    while (1) {
        printf("Player %c's turn.\n", players[currentPlayer]);
        int startX, startY, endX, endY;

        printf("Enter move (startX startY endX endY): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isValidMove(startX, startY, endX, endY, players[currentPlayer])) {
            makeMove(startX, startY, endX, endY);
            printBoard();

            // Switch player
            currentPlayer = 1 - currentPlayer;
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}