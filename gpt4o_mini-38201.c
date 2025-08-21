//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    int playerTurn; // 1 for player 1, -1 for player 2
} Game;

void initializeBoard(Game *game);
void printBoard(Game *game);
int makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol);
int isMoveValid(Game *game, int fromRow, int fromCol, int toRow, int toCol);
void switchPlayer(Game *game);
int hasValidMoves(Game *game);
void playGame(Game *game);

int main() {
    Game game;
    initializeBoard(&game);
    playGame(&game);
    return 0;
}

void initializeBoard(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = 'O'; // Player 1 pieces
                } else if (i > 4) {
                    game->board[i][j] = 'X'; // Player 2 pieces
                } else {
                    game->board[i][j] = '.'; // Empty
                }
            } else {
                game->board[i][j] = '.'; // Empty squares
            }
        }
    }
    game->playerTurn = 1; // Player 1 starts
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (isMoveValid(game, fromRow, fromCol, toRow, toCol)) {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = '.';
        return 1; // Move successful
    }
    return 0; // Move failed
}

int isMoveValid(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    int direction = game->playerTurn == 1 ? -1 : 1;
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return 0;
    if (game->board[toRow][toCol] != '.') return 0; // Must land on empty square
    if (abs(toRow - fromRow) == 1 && abs(toCol - fromCol) == 1) {
        return (game->board[fromRow][fromCol] == (game->playerTurn == 1 ? 'O' : 'X'));
    }
    if (abs(toRow - fromRow) == 2 && abs(toCol - fromCol) == 2) {
        int capturedRow = (fromRow + toRow) / 2;
        int capturedCol = (fromCol + toCol) / 2;
        char capturedPiece = game->board[capturedRow][capturedCol];
        return (capturedPiece != '.' && (game->playerTurn == 1 ? capturedPiece == 'X' : capturedPiece == 'O'));
    }
    return 0; // Invalid move
}

void switchPlayer(Game *game) {
    game->playerTurn *= -1; // Switch between 1 and -1
}

int hasValidMoves(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((game->board[i][j] == (game->playerTurn == 1 ? 'O' : 'X'))) {
                // Check all possible moves for this piece
                for (int rowOffset = -2; rowOffset <= 2; rowOffset++) {
                    for (int colOffset = -2; colOffset <= 2; colOffset++) {
                        if (abs(rowOffset) == abs(colOffset) && (rowOffset != 0 || colOffset != 0)) {
                            int toRow = i + rowOffset;
                            int toCol = j + colOffset;
                            if (isMoveValid(game, i, j, toRow, toCol)) {
                                return 1; // Valid move found
                            }
                        }
                    }
                }
            }
        }
    }
    return 0; // No valid moves
}

void playGame(Game *game) {
    while (1) {
        printBoard(game);
        if (!hasValidMoves(game)) {
            printf("Player %d has no valid moves. Game over!\n", game->playerTurn == 1 ? 1 : 2);
            break;
        }
        int fromRow, fromCol, toRow, toCol;
        printf("Player %d's turn. Enter move (e.g., 1A 2B): ", game->playerTurn == 1 ? 1 : 2);
        char from[3], to[3];
        scanf("%s %s", from, to);
        fromRow = from[0] - '1';
        fromCol = from[1] - 'A';
        toRow = to[0] - '1';
        toCol = to[1] - 'A';

        if (!makeMove(game, fromRow, fromCol, toRow, toCol)) {
            printf("Invalid move, try again.\n");
        } else {
            switchPlayer(game);
        }
    }
}