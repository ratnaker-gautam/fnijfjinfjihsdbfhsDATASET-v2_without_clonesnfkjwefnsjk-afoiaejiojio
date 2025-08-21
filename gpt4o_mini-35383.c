//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int isValidMove(int startX, int startY, int endX, int endY);
void movePiece(int startX, int startY, int endX, int endY);
void aiMove();
int isGameOver();
void getUserMove();

int main() {
    initializeBoard();
    srand(time(NULL));

    while (1) {
        printBoard();
        getUserMove();
        if (isGameOver()) {
            printf("Game over! You won!\n");
            break;
        }
        aiMove();
        if (isGameOver()) {
            printf("Game over! AI won!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard() {
    const char *initial[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(board[i], initial[i]);
    }
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] == '.' ? '.' : board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Simple validation - only allows movement to an empty spot or to capture an opponent's piece
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0;
    char movingPiece = board[startX][startY];
    char targetPiece = board[endX][endY];

    if (targetPiece == '.' || (movingPiece >= 'A' && targetPiece >= 'a') || (movingPiece <= 'Z' && targetPiece <= 'Z')) {
        return 1;
    }
    return 0;
}

void movePiece(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

void aiMove() {
    int startX, startY, endX, endY;
    do {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    } while (!isValidMove(startX, startY, endX, endY) || board[startX][startY] == '.');

    printf("AI moves from %c%d to %c%d\n", startY + 'a', SIZE - startX, endY + 'a', SIZE - endX);
    movePiece(startX, startY, endX, endY);
}

int isGameOver() {
    // AI winning or player's pieces check (very simple check)
    int playerKing = 0, aiKing = 0;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char piece = board[i][j];
            if (piece == 'K') playerKing++;
            if (piece == 'k') aiKing++;
        }
    }
    return playerKing == 0 || aiKing == 0;
}

void getUserMove() {
    char start[3], end[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", start, end);

    int startX = SIZE - (start[1] - '0');
    int startY = start[0] - 'a';
    int endX = SIZE - (end[1] - '0');
    int endY = end[0] - 'a';

    if (isValidMove(startX, startY, endX, endY)) {
        movePiece(startX, startY, endX, endY);
    } else {
        printf("Invalid move. Try again.\n");
        getUserMove();
    }
}