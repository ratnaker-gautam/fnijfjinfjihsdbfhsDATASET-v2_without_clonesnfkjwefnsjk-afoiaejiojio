//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard* chessBoard) {
    // Initialize the chessboard with pieces
    char initialBoard[SIZE][SIZE] = {
        {BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, BLACK},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE, WHITE},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}
    };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            chessBoard->board[i][j] = initialBoard[i][j];
        }
    }
}

void printBoard(ChessBoard* chessBoard) {
    printf("  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", chessBoard->board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isOnBoard(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int isMoveValid(ChessBoard* chessBoard, int startX, int startY, int endX, int endY) {
    char movingPiece = chessBoard->board[startX][startY];
    char targetPiece = chessBoard->board[endX][endY];

    // Only allow moving to empty spots or to capture opponent's pieces
    if (targetPiece == EMPTY || (movingPiece == WHITE && targetPiece == BLACK) || (movingPiece == BLACK && targetPiece == WHITE)) {
        return 1; // Move is valid
    }
    return 0; // Invalid move
}

void makeMove(ChessBoard* chessBoard, int startX, int startY, int endX, int endY) {
    chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
    chessBoard->board[startX][startY] = EMPTY;
}

void randomAIMove(ChessBoard* chessBoard) {
    int startX, startY, endX, endY;

    while (1) {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;

        if (isMoveValid(chessBoard, startX, startY, endX, endY) && chessBoard->board[startX][startY] == BLACK) {
            printf("AI moves: %c%d to %c%d\n", 'A' + startY, 8 - startX, 'A' + endY, 8 - endX);
            makeMove(chessBoard, startX, startY, endX, endY);
            break;
        }
    }
}

void playerMove(ChessBoard* chessBoard) {
    char start[3], end[3];
    int startX, startY, endX, endY;

    printf("Enter your move (e.g., E2 E4): ");
    scanf("%s %s", start, end);

    startX = 8 - (start[1] - '0');
    startY = start[0] - 'A';
    endX = 8 - (end[1] - '0');
    endY = end[0] - 'A';

    if (isMoveValid(chessBoard, startX, startY, endX, endY) && chessBoard->board[startX][startY] == WHITE) {
        makeMove(chessBoard, startX, startY, endX, endY);
    } else {
        printf("Invalid move. Try again.\n");
        playerMove(chessBoard);
    }
}

int main() {
    srand(time(0));
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    printf("Welcome to the Chess Game!\n");
    printBoard(&chessBoard);
    
    while (1) {
        playerMove(&chessBoard);
        printBoard(&chessBoard);
        randomAIMove(&chessBoard);
        printBoard(&chessBoard);
    }

    return 0;
}