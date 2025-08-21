//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard);
void printBoard(ChessBoard *chessboard);
int movePiece(ChessBoard *chessboard, int startX, int startY, int endX, int endY);
void aiMove(ChessBoard *chessboard);
int isLegalMove(ChessBoard *chessboard, int startX, int startY, int endX, int endY);
void clearInputBuffer();

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    printf("Welcome to the Cheerful Chess Game!\n");
    
    while (1) {
        printBoard(&chessboard);
        
        int startX, startY, endX, endY;
        printf("Your Turn! Enter your move (e.g., 6 4 4 4): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        clearInputBuffer();
        
        if (!movePiece(&chessboard, startX, startY, endX, endY)) {
            printf("Oops! Invalid Move! Try again!\n");
        } else {
            printf("Great Move! Now it's the AI's turn.\n");
            aiMove(&chessboard);
        }
    }
    return 0;
}

void initializeBoard(ChessBoard *chessboard) {
    const char *initLayout[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(chessboard->board[i], initLayout[i]);
    }
}

void printBoard(ChessBoard *chessboard) {
    printf("\n   A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", chessboard->board[i][j] == ' ' ? '.' : chessboard->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n\n");
}

int movePiece(ChessBoard *chessboard, int startX, int startY, int endX, int endY) {
    // Adjusting for 0-indexed board
    startX = SIZE - 1 - startX;
    startY = startY - 1;
    endX = SIZE - 1 - endX;
    endY = endY - 1;
    
    if (isLegalMove(chessboard, startX, startY, endX, endY)) {
        chessboard->board[endX][endY] = chessboard->board[startX][startY];
        chessboard->board[startX][startY] = ' ';
        return 1; // Move successful
    }
    return 0; // Move unsuccessful
}

void aiMove(ChessBoard *chessboard) {
    int startX, startY, endX, endY;
    srand(time(NULL));
    
    do {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    } while (!movePiece(chessboard, startX, startY, endX, endY));

    printf("AI moved from (%d %d) to (%d %d)!\n", SIZE - 1 - startX, startY + 1, SIZE - 1 - endX, endY + 1);
}

int isLegalMove(ChessBoard *chessboard, int startX, int startY, int endX, int endY) {
    // Add simple rules for now: just check if destination is empty or occupied by opponent
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0; // Out of range
    }
    
    if (chessboard->board[startX][startY] == ' ') {
        return 0; // No piece to move
    }
    
    char targetPiece = chessboard->board[endX][endY];
    if (targetPiece != ' ' && (targetPiece >= 'A' && targetPiece <= 'Z')) {
        return 0; // Can't capture own piece
    }
    
    return 1; // Move is legal
}

void clearInputBuffer() {
    while (getchar() != '\n');
}