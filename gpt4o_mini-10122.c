//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard() {
    const char* pieces = " rnbqkbnr ";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0) {
                board[i][j] = pieces[j];
            } else if (i == 1) {
                board[i][j] = 'p';
            } else if (i == 6) {
                board[i][j] = 'P';
            } else if (i == 7) {
                board[i][j] = pieces[j] - 32; // Uppercase
            } else {
                board[i][j] = '.';
            }
        }
    }
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(int srcX, int srcY, int destX, int destY) {
    char piece = board[srcX][srcY];
    // For simplicity, we'll only allow pawn movement logic here
    if (piece == 'P') {
        return (destX == srcX - 1 && destY == srcY) || 
               (srcX == 6 && destX == 4 && destY == srcY); // Two squares forward
    } else if (piece == 'p') {
        return (destX == srcX + 1 && destY == srcY) || 
               (srcX == 1 && destX == 3 && destY == srcY); // Two squares forward
    }
    return 0; // Invalid move
}

void makeRandomMove() {
    int srcX, srcY, destX, destY;
    while (1) {
        srcX = rand() % SIZE;
        srcY = rand() % SIZE;
        destX = rand() % SIZE;
        destY = rand() % SIZE;

        if (isMoveValid(srcX, srcY, destX, destY) && board[srcX][srcY] != '.') {
            board[destX][destY] = board[srcX][srcY]; // Move piece
            board[srcX][srcY] = '.'; // Vacate original position
            printf("AI moves %c%d to %c%d\n", srcY + 'a', SIZE - srcX, destY + 'a', SIZE - destX);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    printBoard();

    while (1) {
        char playerMove[5];
        printf("Your move (e.g., e2 e4): ");
        scanf("%s %s", playerMove, playerMove + 3);

        int srcX = SIZE - (playerMove[1] - '0'); // Convert to board coordinates
        int srcY = playerMove[0] - 'a';
        int destX = SIZE - (playerMove[4] - '0');
        int destY = playerMove[3] - 'a';

        if (isMoveValid(srcX, srcY, destX, destY) && board[srcX][srcY] != '.') {
            board[destX][destY] = board[srcX][srcY];
            board[srcX][srcY] = '.';
            printf("You move %c%d to %c%d\n", playerMove[0], playerMove[1], playerMove[3], playerMove[4]);
            printBoard();

            printf("AI's turn...\n");
            makeRandomMove();
            printBoard();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}