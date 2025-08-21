//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int blackPawnCount;
    int whitePawnCount;
} GameState;

// Function prototypes
void initializeBoard(GameState *gameState);
void displayBoard(const GameState *gameState);
int isValidMove(const GameState *gameState, int startRow, int startCol, int endRow, int endCol, char player);
void makeMove(GameState *gameState, int startRow, int startCol, int endRow, int endCol);
int pawnAI(const GameState *gameState, char player);
void switchPlayer(char *player);
void playGame();

int main() {
    printf("Sherlock Holmes Chess AI\n");
    playGame();
    return 0;
}

void playGame() {
    GameState gameState;
    char currentPlayer = WHITE;

    initializeBoard(&gameState);
    
    while (1) {
        displayBoard(&gameState);
        if (currentPlayer == WHITE) {
            printf("White's turn (W)\n");
            int startRow, startCol, endRow, endCol;

            printf("Enter your move (startRow startCol endRow endCol): ");
            scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

            if (isValidMove(&gameState, startRow, startCol, endRow, endCol, currentPlayer)) {
                makeMove(&gameState, startRow, startCol, endRow, endCol);
            } else {
                printf("Invalid move!\n");
                continue;
            }
        } else {
            printf("Black AI's turn\n");
            pawnAI(&gameState, currentPlayer);
        }

        switchPlayer(&currentPlayer);
    }
}

void initializeBoard(GameState *gameState) {
    memset(gameState->board, EMPTY, sizeof(gameState->board));

    // Placing initial pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        gameState->board[1][i] = WHITE;
        gameState->board[6][i] = BLACK;
    }
    gameState->whitePawnCount = BOARD_SIZE;
    gameState->blackPawnCount = BOARD_SIZE;
}

void displayBoard(const GameState *gameState) {
    printf("\nCurrent Board:\n");
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", gameState->board[i][j]);
        }
        printf("\n");
    }
    printf("  0 1 2 3 4 5 6 7\n");
}

int isValidMove(const GameState *gameState, int startRow, int startCol, int endRow, int endCol, char player) {
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0; // Move is out of bounds
    }

    if (gameState->board[startRow][startCol] != player) {
        return 0; // Not the player's piece
    }

    if (gameState->board[endRow][endCol] != EMPTY) {
        return 0; // Destination is not empty
    }

    // Simple movement validation for pawns
    if (player == WHITE && startRow + 1 == endRow && startCol == endCol) {
        return 1; // Move forward
    } else if (player == BLACK && startRow - 1 == endRow && startCol == endCol) {
        return 1; // Move forward
    }

    return 0; // Invalid move
}

void makeMove(GameState *gameState, int startRow, int startCol, int endRow, int endCol) {
    gameState->board[endRow][endCol] = gameState->board[startRow][startCol];
    gameState->board[startRow][startCol] = EMPTY;
}

int pawnAI(const GameState *gameState, char player) {
    printf("AI is contemplating...\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (gameState->board[i][j] == player) {
                // Try to move the pawn
                int newRow = (player == BLACK) ? i - 1 : i + 1;
                if (isValidMove(gameState, i, j, newRow, j, player)) {
                    printf("AI moves pawn from (%d, %d) to (%d, %d)\n", i, j, newRow, j);
                    makeMove((GameState *)gameState, i, j, newRow, j);
                    return 1;
                }
            }
        }
    }
    printf("No valid moves available for AI.\n");
    return 0;
}

void switchPlayer(char *player) {
    if (*player == WHITE) {
        *player = BLACK;
    } else {
        *player = WHITE;
    }
}