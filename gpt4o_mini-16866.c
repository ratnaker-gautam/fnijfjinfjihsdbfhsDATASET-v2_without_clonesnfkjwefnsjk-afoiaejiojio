//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Game;

// Function prototypes
void initializeBoard(Game *game);
void printBoard(Game *game);
int movePiece(Game *game, int startRow, int startCol, int endRow, int endCol, Piece player);
int isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol, Piece player);
void swap(Piece *a, Piece *b);
int isGameOver(Game *game);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                game->board[i][j] = PLAYER1;
            } else if ((i + j) % 2 == 1 && i > 4) {
                game->board[i][j] = PLAYER2;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case PLAYER1: printf("X "); break;
                case PLAYER2: printf("O "); break;
            }
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol, Piece player) {
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[endRow][endCol] != EMPTY) {
        return 0;
    }
    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    if (player == PLAYER1 && rowDiff == 1 && abs(colDiff) == 1) {
        return 1;
    }
    if (player == PLAYER2 && rowDiff == -1 && abs(colDiff) == 1) {
        return 1;
    }
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int jumpedRow = (startRow + endRow) / 2;
        int jumpedCol = (startCol + endCol) / 2;
        if (game->board[jumpedRow][jumpedCol] != EMPTY && game->board[jumpedRow][jumpedCol] != player) {
            return 1; 
        }
    }
    return 0;
}

int movePiece(Game *game, int startRow, int startCol, int endRow, int endCol, Piece player) {
    if (!isValidMove(game, startRow, startCol, endRow, endCol, player)) {
        return 0; 
    }
    game->board[endRow][endCol] = player;
    game->board[startRow][startCol] = EMPTY;
    if (abs(endRow - startRow) == 2) {
        int jumpedRow = (startRow + endRow) / 2;
        int jumpedCol = (startCol + endCol) / 2;
        game->board[jumpedRow][jumpedCol] = EMPTY; 
    }
    return 1;
}

int isGameOver(Game *game) {
    int player1Count = 0, player2Count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1Count++;
            if (game->board[i][j] == PLAYER2) player2Count++;
        }
    }
    return player1Count == 0 || player2Count == 0;
}

void playGame() {
    Game game;
    initializeBoard(&game);
    Piece currentPlayer = PLAYER1;
    int startRow, startCol, endRow, endCol;
    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %d's turn. Enter your move (e.g. A3 B4): ", currentPlayer == PLAYER1 ? 1 : 2);
        char start[3], end[3];
        scanf("%s %s", start, end);
        startRow = 8 - (start[1] - '0'); // Convert input to row index
        startCol = start[0] - 'A';      // Convert input to column index
        endRow = 8 - (end[1] - '0');    // Convert input to row index
        endCol = end[0] - 'A';          // Convert input to column index

        if (!movePiece(&game, startRow, startCol, endRow, endCol, currentPlayer)) {
            printf("Invalid move, try again.\n");
            continue;
        }
        currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
    }
    printf("Game over!\n");
}