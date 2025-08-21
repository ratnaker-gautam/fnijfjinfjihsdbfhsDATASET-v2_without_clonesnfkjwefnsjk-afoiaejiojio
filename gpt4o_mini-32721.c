//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef char Piece;  // Define the type for pieces

typedef enum { EMPTY, WHITE, BLACK } Square; // Defines the states of squares

typedef struct {
    Square board[SIZE][SIZE];
} GameState;

// Function declarations
void initializeBoard(GameState* game);
void printBoard(const GameState* game);
int isValidMove(GameState* game, int startX, int startY, int endX, int endY, Square player);
void movePiece(GameState* game, int startX, int startY, int endX, int endY);
int isInBounds(int x, int y);
int hasWon(GameState* game, Square player);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    GameState game;
    initializeBoard(&game);
    Square currentPlayer = WHITE;

    while (1) {
        printBoard(&game);
        printf("Current player: %s\n", currentPlayer == WHITE ? "White" : "Black");
        
        int startX, startY, endX, endY;

        printf("Enter your move (startX startY endX endY): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isValidMove(&game, startX, startY, endX, endY, currentPlayer)) {
            movePiece(&game, startX, startY, endX, endY);

            if (hasWon(&game, currentPlayer)) {
                printBoard(&game);
                printf("%s wins!\n", currentPlayer == WHITE ? "White" : "Black");
                break;
            }
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void initializeBoard(GameState* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0 && (i < 3)) {
                game->board[i][j] = BLACK;
            } else if ((i + j) % 2 != 0 && (i > 4)) {
                game->board[i][j] = WHITE;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(const GameState* game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            char display = '.';
            if (game->board[i][j] == WHITE) display = 'W';
            if (game->board[i][j] == BLACK) display = 'B';
            printf("%c ", display);
        }
        printf("\n");
    }
}

int isInBounds(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

int isValidMove(GameState* game, int startX, int startY, int endX, int endY, Square player) {
    if (!isInBounds(startX, startY) || !isInBounds(endX, endY)) return 0;
    if (game->board[startX][startY] != player) return 0;
    if (game->board[endX][endY] != EMPTY) return 0;

    int dx = endX - startX;
    int dy = endY - startY;

    // Check for a valid diagonal move
    if (abs(dx) == 1 && abs(dy) == 1) return 1;

    // Check for capturing move
    if ((abs(dx) == 2 && abs(dy) == 2)) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (game->board[midX][midY] != EMPTY && game->board[midX][midY] != player) return 1;
    }
    
    return 0;
}

void movePiece(GameState* game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    // Check for capturing
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = EMPTY; // Capture the opponent's piece
    }
}

int hasWon(GameState* game, Square player) {
    // Check if the opponent has any pieces left
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] != EMPTY && game->board[i][j] != player) {
                return 0; // Opponent still has pieces
            }
        }
    }
    return 1; // Player has won
}