//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} ChessGame;

void initializeBoard(ChessGame* game);
void printBoard(const ChessGame* game);
bool isValidMove(const ChessGame* game, int startX, int startY, int endX, int endY);
bool isMoveInBounds(int x, int y);
bool isPathClear(const ChessGame* game, int startX, int startY, int endX, int endY);
void makeMove(ChessGame* game, int startX, int startY, int endX, int endY);
void switchPlayer(ChessGame* game);
bool isCheckmate(const ChessGame* game);
bool isCheck(const ChessGame* game);
void getMoveFromPlayer(int* startX, int* startY, int* endX, int* endY);
void getAIInput(int* startX, int* startY, int* endX, int* endY);
void generateRandomMove(const ChessGame* game, int* startX, int* startY, int* endX, int* endY);
bool isKingInDanger(const ChessGame* game, char kingPlayer);

int main() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);

    while (!isCheckmate(&game)) {
        int startX, startY, endX, endY;

        if (game.currentPlayer == 'W') {
            getMoveFromPlayer(&startX, &startY, &endX, &endY);
        } else {
            getAIInput(&startX, &startY, &endX, &endY);
        }

        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            printBoard(&game);
            switchPlayer(&game);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    printf("%c is in checkmate! Game over.\n", game.currentPlayer);
    return 0;
}

void initializeBoard(ChessGame* game) {
    const char *initialBoard[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    memcpy(game->board, initialBoard, sizeof(initialBoard));
    game->currentPlayer = 'W'; // White starts first
}

void printBoard(const ChessGame* game) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j] == '.' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(const ChessGame* game, int startX, int startY, int endX, int endY) {
    if (!isMoveInBounds(startX, startY) || !isMoveInBounds(endX, endY)) 
        return false;
    
    char movingPiece = game->board[startX][startY];
    char targetPiece = game->board[endX][endY];

    if ((movingPiece == '.' || (movingPiece >= 'A' && movingPiece <= 'Z' && game->currentPlayer == 'B') ||
        (movingPiece >= 'a' && movingPiece <= 'z' && game->currentPlayer == 'W'))) {
        return false; // Invalid piece or piece not belong to player
    }

    // Simplified Move Validation (Add specific piece movements)
    if (movingPiece == 'P' || movingPiece == 'p') {
        if (abs(endX - startX) == 1 && endY == startY && targetPiece == '.')
            return true; // Simple Pawn move
    }
    
    // TODO: Implement checks for other pieces (Rooks, Knights, Bishops, etc.)
    
    // Check path clear for simplification (like Rooks)
    if (isPathClear(game, startX, startY, endX, endY)) {
        if (targetPiece == '.' || (targetPiece >= 'A' && targetPiece <= 'Z' && movingPiece >= 'a') ||
            (targetPiece >= 'a' && targetPiece <= 'z' && movingPiece < 'a')) {
            return true; // Target piece is empty or capturing opponent's piece
        }
    }
    
    return false;
}

bool isMoveInBounds(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

bool isPathClear(const ChessGame* game, int startX, int startY, int endX, int endY) {
    int dx = (endX - startX) ? (endX - startX) / abs(endX - startX) : 0;
    int dy = (endY - startY) ? (endY - startY) / abs(endY - startY) : 0;
    
    int x = startX + dx;
    int y = startY + dy;
    
    while (x != endX || y != endY) {
        if (game->board[x][y] != '.') {
            return false; // There's a piece blocking the path
        }
        x += dx;
        y += dy;
    }
    
    return true;
}

void makeMove(ChessGame* game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = '.';
}

void switchPlayer(ChessGame* game) {
    game->currentPlayer = (game->currentPlayer == 'W') ? 'B' : 'W';
}

bool isCheckmate(const ChessGame* game) {
    // Simplified checkmate logic (to be completed)
    return false;
}

bool isCheck(const ChessGame* game) {
    return isKingInDanger(game, game->currentPlayer);
}

void getMoveFromPlayer(int* startX, int* startY, int* endX, int* endY) {
    printf("Enter your move (startX startY endX endY): ");
    scanf("%d %d %d %d", startX, startY, endX, endY);
}

void getAIInput(int* startX, int* startY, int* endX, int* endY) {
    generateRandomMove(NULL, startX, startY, endX, endY); // Placeholder for better AI logic
}

void generateRandomMove(const ChessGame* game, int* startX, int* startY, int* endX, int* endY) {
    do {
        *startX = rand() % BOARD_SIZE;
        *startY = rand() % BOARD_SIZE;
        *endX = rand() % BOARD_SIZE;
        *endY = rand() % BOARD_SIZE;
    } while (!isValidMove(game, *startX, *startY, *endX, *endY)); // Repeat until a valid move is found
}

bool isKingInDanger(const ChessGame* game, char kingPlayer) {
    // Implement king danger check logic
    return false;
}