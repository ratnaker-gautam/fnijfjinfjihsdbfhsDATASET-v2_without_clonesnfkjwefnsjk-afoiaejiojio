//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    int turn; // 0 for white, 1 for black
} GameState;

// Function prototypes
void initializeBoard(GameState *game);
void printBoard(const GameState *game);
int isValidMove(GameState *game, int fromX, int fromY, int toX, int toY);
void makeMove(GameState *game, int fromX, int fromY, int toX, int toY);
int aiMove(GameState *game);

int main() {
    GameState game;
    initializeBoard(&game);

    while (1) {
        printBoard(&game);

        if (game.turn == 0) { // White's turn
            int fromX, fromY, toX, toY;
            printf("Enter your move (fromX fromY toX toY): ");
            scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);

            if (isValidMove(&game, fromX, fromY, toX, toY)) {
                makeMove(&game, fromX, fromY, toX, toY);
                game.turn = 1; // Switch to black's turn
            } else {
                printf("Invalid move. Try again.\n");
            }
        } else { // Black's turn (AI)
            aiMove(&game);
            game.turn = 0; // Switch back to white's turn
        }
    }

    return 0;
}

void initializeBoard(GameState *game) {
    // Set empty board
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            game->board[i][j] = EMPTY;
        }
    }

    // Set white pieces
    game->board[0][0] = ROOK;
    game->board[0][1] = KNIGHT;
    game->board[0][2] = BISHOP;
    game->board[0][3] = QUEEN;
    game->board[0][4] = KING;
    game->board[0][5] = BISHOP;
    game->board[0][6] = KNIGHT;
    game->board[0][7] = ROOK;
    for (int j = 0; j < SIZE; ++j) {
        game->board[1][j] = PAWN;
    }

    // Set black pieces
    game->board[7][0] = ROOK;
    game->board[7][1] = KNIGHT;
    game->board[7][2] = BISHOP;
    game->board[7][3] = QUEEN;
    game->board[7][4] = KING;
    game->board[7][5] = BISHOP;
    game->board[7][6] = KNIGHT;
    game->board[7][7] = ROOK;
    for (int j = 0; j < SIZE; ++j) {
        game->board[6][j] = PAWN;
    }

    game->turn = 0; // White starts first
}

void printBoard(const GameState *game) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            switch (game->board[i][j]) {
                case EMPTY:    printf(". "); break;
                case PAWN:     printf("P "); break;
                case ROOK:     printf("R "); break;
                case KNIGHT:   printf("N "); break;
                case BISHOP:   printf("B "); break;
                case QUEEN:    printf("Q "); break;
                case KING:     printf("K "); break;
            }
        }
        printf("\n");
    }
}

int isValidMove(GameState *game, int fromX, int fromY, int toX, int toY) {
    // Basic validation for demo purposes
    if (fromX < 0 || fromX >= SIZE || fromY < 0 || fromY >= SIZE ||
        toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE) {
        return 0; // Out of bounds
    }
    if (game->board[fromX][fromY] == EMPTY) {
        return 0; // No piece to move
    }
    if (game->board[toX][toY] != EMPTY && game->turn == 0 && game->board[toX][toY] < PAWN) {
        return 0; // Cannot capture own piece
    }
    if (game->board[toX][toY] != EMPTY && game->turn == 1 && game->board[toX][toY] >= PAWN) {
        return 0; // Cannot capture own piece
    }
    return 1; // Valid move
}

void makeMove(GameState *game, int fromX, int fromY, int toX, int toY) {
    game->board[toX][toY] = game->board[fromX][fromY];
    game->board[fromX][fromY] = EMPTY;
}

int aiMove(GameState *game) {
    // Simple AI that just makes a random valid move
    for (int fromX = 0; fromX < SIZE; fromX++) {
        for (int fromY = 0; fromY < SIZE; fromY++) {
            if (game->board[fromX][fromY] != EMPTY && game->board[fromX][fromY] >= PAWN) {
                for (int toX = 0; toX < SIZE; toX++) {
                    for (int toY = 0; toY < SIZE; toY++) {
                        if (isValidMove(game, fromX, fromY, toX, toY)) {
                            makeMove(game, fromX, fromY, toX, toY);
                            printf("AI moves from (%d, %d) to (%d, %d)\n", fromX, fromY, toX, toY);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}