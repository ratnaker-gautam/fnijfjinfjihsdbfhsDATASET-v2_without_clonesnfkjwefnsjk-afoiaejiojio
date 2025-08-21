//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '
#define BLACK 'b'
#define WHITE 'w'

char board[SIZE][SIZE];
char playerColor;

void initializeBoard() {
    memset(board, EMPTY, sizeof(board));
    // Setting up pawns
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = BLACK; // black pawns
        board[6][i] = WHITE; // white pawns
    }
    // Other pieces (simplified)
    board[0][0] = board[0][7] = BLACK; // rooks
    board[0][1] = board[0][6] = BLACK; // knights
    board[0][2] = board[0][5] = BLACK; // bishops
    board[0][3] = BLACK; // queen
    board[0][4] = BLACK; // king
    
    board[7][0] = board[7][7] = WHITE; // rooks
    board[7][1] = board[7][6] = WHITE; // knights
    board[7][2] = board[7][5] = WHITE; // bishops
    board[7][3] = WHITE; // queen
    board[7][4] = WHITE; // king
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Simple boundary check and whether the destination is empty
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0;
    }
    if (board[endX][endY] != EMPTY && board[endX][endY] == board[startX][startY]) {
        return 0; // Can't capture own piece
    }
    return 1; // Valid move (this will eventually need more sophistication
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void aiMove() {
    int startX, startY, endX, endY;
    srand(time(NULL));
    do {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    } while (!isValidMove(startX, startY, endX, endY) || board[startX][startY] != BLACK);
    
    printf("AI moves: %c%d to %c%d\n", startY + 'a', startX + 1, endY + 'a', endX + 1);
    makeMove(startX, startY, endX, endY);
}

int main() {
    initializeBoard();
    playerColor = WHITE;

    while (1) {
        printBoard();
        if (playerColor == WHITE) {
            char move[5];
            printf("Enter your move (e.g., a2 a3): ");
            fgets(move, sizeof(move), stdin);
            int startY = move[0] - 'a';
            int startX = move[1] - '1';
            int endY = move[3] - 'a';
            int endX = move[4] - '1';

            if (isValidMove(startX, startY, endX, endY)) {
                makeMove(startX, startY, endX, endY);
                playerColor = BLACK;
            } else {
                printf("Invalid move! Try again.\n");
            }
        } else {
            aiMove();
            playerColor = WHITE;
        }
    }
    return 0;
}