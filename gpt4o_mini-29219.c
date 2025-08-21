//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define KING 'K'
#define QUEEN 'Q'
#define ROOK 'R'
#define BISHOP 'B'
#define KNIGHT 'N'

const char *pieces = " PRNBKQ";
char board[SIZE][SIZE];

void initializeBoard() {
    memcpy(board, (char[][SIZE]) {
        { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK },
        { PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { -PAWN, -PAWN, -PAWN, -PAWN, -PAWN, -PAWN, -PAWN, -PAWN },
        { -ROOK, -KNIGHT, -BISHOP, -QUEEN, -KING, -BISHOP, -KNIGHT, -ROOK }
    }, sizeof(board));
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] ? board[i][j] : EMPTY);
        }
        printf("\n");
    }
}

int isInBounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int turn = 1; // 1 for white, -1 for black

int isMoveLegal(int startX, int startY, int endX, int endY) {
    // Simple legality check: moving to an empty square or an opponent's piece
    if (!isInBounds(endX, endY)) return 0;
    if (board[endX][endY] == EMPTY || 
        (board[startX][startY] * turn > 0 && board[endX][endY] * turn < 0)) {
        return 1;
    }
    return 0;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void aiMove() {
    int startX, startY, endX, endY;
    do {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    } while (!isMoveLegal(startX, startY, endX, endY));
    makeMove(startX, startY, endX, endY);
}

void playerMove() {
    char move[5];
    printf("Enter your move (e.g., e2 e4): ");
    fgets(move, sizeof(move), stdin);
    int startX = SIZE - (move[1] - '0');
    int startY = move[0] - 'a';
    int endX = SIZE - (move[4] - '0');
    int endY = move[3] - 'a';

    if (isMoveLegal(startX, startY, endX, endY)) {
        makeMove(startX, startY, endX, endY);
    } else {
        printf("Illegal move, try again.\n");
        playerMove(); // Retry on illegal move
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    
    while (1) {
        printBoard();
        if (turn == 1) {
            playerMove();
        } else {
            printf("AI is making a move...\n");
            aiMove();
        }
        turn = -turn; // Switch turn between player and AI
    }

    return 0;
}