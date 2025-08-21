//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

typedef struct {
    char board[SIZE][SIZE];
    char turn;
} Game;

void initializeBoard(Game *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    game->turn = WHITE;

    // Place pieces on the board
    game->board[0][0] = game->board[0][7] = 'R'; // Rooks
    game->board[0][1] = game->board[0][6] = 'N'; // Knights
    game->board[0][2] = game->board[0][5] = 'B'; // Bishops
    game->board[0][3] = 'Q'; // Queen
    game->board[0][4] = 'K'; // King

    for(int i = 0; i < SIZE; i++) {
        game->board[1][i] = 'P'; // Pawns
    }

    // Black pieces
    game->board[7][0] = game->board[7][7] = 'r';
    game->board[7][1] = game->board[7][6] = 'n';
    game->board[7][2] = game->board[7][5] = 'b';
    game->board[7][3] = 'q';
    game->board[7][4] = 'k';

    for(int i = 0; i < SIZE; i++) {
        game->board[6][i] = 'p';
    }
}

void printBoard(Game *game) {
    for(int i = SIZE - 1; i >= 0; i--) {
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("Turn: %c\n", game->turn);
}

int isValidMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    // Basic validation: check within bounds
    if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE ||
        toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return 0; // Invalid move
    }

    char piece = game->board[fromRow][fromCol];
    char targetPiece = game->board[toRow][toCol];

    // Prevent moving to a square occupied by your own piece
    if ((piece >= 'A' && piece <= 'Z' && targetPiece >= 'A' && targetPiece <= 'Z') ||
        (piece >= 'a' && piece <= 'z' && targetPiece >= 'a' && targetPiece <= 'z')) {
        return 0; // Invalid move
    }
    return 1; // Valid move
}

void makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (isValidMove(game, fromRow, fromCol, toRow, toCol)) {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = EMPTY;
        game->turn = (game->turn == WHITE) ? BLACK : WHITE;
    } else {
        printf("Invalid move!\n");
    }
}

int minimax(Game *game, int depth, int maximizingPlayer) {
    // Simple evaluation of the board
    // This can be enhanced with better heuristics later
    int score = 0;
    char piece;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            piece = game->board[r][c];
            if (piece == 'P') score += 1;
            if (piece == 'R') score += 5;
            if (piece == 'N') score += 3;
            if (piece == 'B') score += 3;
            if (piece == 'Q') score += 9;
            if (piece == 'K') score += 0; // King doesn't count unless in check
            if (piece == 'p') score -= 1;
            if (piece == 'r') score -= 5;
            if (piece == 'n') score -= 3;
            if (piece == 'b') score -= 3;
            if (piece == 'q') score -= 9;
            if (piece == 'k') score -= 0; // King doesn't count unless in check
        }
    }
    return (maximizingPlayer) ? score : -score;
}

void aiMove(Game *game) {
    int bestScore = -9999;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (game->board[r][c] >= 'a' && game->board[r][c] <= 'z') { // AI piece
                for (int i = 0; i < SIZE; i++) {
                    for (int j = 0; j < SIZE; j++) {
                        if (isValidMove(game, r, c, i, j)) {
                            char temp = game->board[i][j]; // Save target square
                            makeMove(game, r, c, i, j);
                            int score = minimax(game, 0, 0);
                            if (score > bestScore) {
                                bestScore = score;
                            }
                            // Undo the move
                            game->board[r][c] = game->board[i][j];
                            game->board[i][j] = temp;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    Game game;
    initializeBoard(&game);
    while (1) {
        printBoard(&game);
        if (game.turn == WHITE) {
            int fromRow, fromCol, toRow, toCol;
            printf("Enter your move (fromRow fromCol toRow toCol): ");
            scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
            makeMove(&game, fromRow, fromCol, toRow, toCol);
        } else {
            printf("AI's turn.\n");
            aiMove(&game);
        }
    }
    return 0;
}