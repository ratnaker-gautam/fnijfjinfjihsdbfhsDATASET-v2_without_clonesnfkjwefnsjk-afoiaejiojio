//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define MAX_DEPTH 3

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } PlayerColor;

typedef struct {
    PieceType type;
    PlayerColor color;
} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    PlayerColor turn;
} GameState;

void initializeBoard(GameState *game) {
    memset(game, 0, sizeof(GameState));
    game->turn = WHITE;

    // Place white pieces
    game->board[0][0] = (Piece){ROOK, WHITE};
    game->board[0][1] = (Piece){KNIGHT, WHITE};
    game->board[0][2] = (Piece){BISHOP, WHITE};
    game->board[0][3] = (Piece){QUEEN, WHITE};
    game->board[0][4] = (Piece){KING, WHITE};
    game->board[0][5] = (Piece){BISHOP, WHITE};
    game->board[0][6] = (Piece){KNIGHT, WHITE};
    game->board[0][7] = (Piece){ROOK, WHITE};
    for (int i = 0; i < SIZE; i++)
        game->board[1][i] = (Piece){PAWN, WHITE};

    // Place black pieces
    game->board[7][0] = (Piece){ROOK, BLACK};
    game->board[7][1] = (Piece){KNIGHT, BLACK};
    game->board[7][2] = (Piece){BISHOP, BLACK};
    game->board[7][3] = (Piece){QUEEN, BLACK};
    game->board[7][4] = (Piece){KING, BLACK};
    game->board[7][5] = (Piece){BISHOP, BLACK};
    game->board[7][6] = (Piece){KNIGHT, BLACK};
    game->board[7][7] = (Piece){ROOK, BLACK};
    for (int i = 0; i < SIZE; i++)
        game->board[6][i] = (Piece){PAWN, BLACK};
}

void printBoard(const GameState *game) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j].type == EMPTY)
                printf(". ");
            else
                printf("%c ", game->board[i][j].type + (game->board[i][j].color == WHITE ? 'A' : 'a') - 1);
        }
        printf("\n");
    }
}

int evaluateBoard(const GameState *game) {
    int score = 0;
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            Piece piece = game->board[i][j];
            switch(piece.type) {
                case PAWN:   score += (piece.color == WHITE ? 1 : -1); break;
                case KNIGHT: score += (piece.color == WHITE ? 3 : -3); break;
                case BISHOP: score += (piece.color == WHITE ? 3 : -3); break;
                case ROOK:   score += (piece.color == WHITE ? 5 : -5); break;
                case QUEEN:  score += (piece.color == WHITE ? 9 : -9); break;
                case KING:   score += (piece.color == WHITE ? 100 : -100); break;
                default: break;
            }
        }
    }
    return score;
}

bool isValidMove(const GameState *game, int fromX, int fromY, int toX, int toY) {
    if (toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE)
        return false;
    if (game->board[toX][toY].color == game->board[fromX][fromY].color)
        return false;
    // More intricate rules and piece movement logic can be added here.
    return true;
}

void makeMove(GameState *game, int fromX, int fromY, int toX, int toY) {
    game->board[toX][toY] = game->board[fromX][fromY];
    game->board[fromX][fromY] = (Piece){EMPTY, WHITE};
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

int minimax(GameState *game, int depth, bool maximizingPlayer) {
    if (depth == 0) return evaluateBoard(game);

    int bestValue = maximizingPlayer ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j].color == (maximizingPlayer ? WHITE : BLACK)) {
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(game, i, j, x, y)) {
                            GameState newGame = *game;
                            makeMove(&newGame, i, j, x, y);
                            int value = minimax(&newGame, depth - 1, !maximizingPlayer);
                            bestValue = maximizingPlayer ? (value > bestValue ? value : bestValue) : (value < bestValue ? value : bestValue);
                        }
                    }
                }
            }
        }
    }
    return bestValue;
}

void aiMove(GameState *game) {
    int bestValue = -1000;
    int bestMoveFromX = -1, bestMoveFromY = -1, bestMoveToX = -1, bestMoveToY = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j].color == WHITE) {
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(game, i, j, x, y)) {
                            GameState newGame = *game;
                            makeMove(&newGame, i, j, x, y);
                            int moveValue = minimax(&newGame, MAX_DEPTH, false);

                            if (moveValue > bestValue) {
                                bestValue = moveValue;
                                bestMoveFromX = i;
                                bestMoveFromY = j;
                                bestMoveToX = x;
                                bestMoveToY = y;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bestMoveFromX != -1) {
        makeMove(game, bestMoveFromX, bestMoveFromY, bestMoveToX, bestMoveToY);
        printf("AI moves from (%d,%d) to (%d,%d)\n", bestMoveFromX, bestMoveFromY, bestMoveToX, bestMoveToY);
    }
}

int main() {
    GameState game;
    initializeBoard(&game);
    while (true) {
        printBoard(&game);
        if (game.turn == WHITE) {
            printf("Player's turn (W), enter move (e.g., e2 e4): ");
            char from[3], to[3];
            scanf("%s %s", from, to);
            int fromX = from[1] - '1', fromY = from[0] - 'a';
            int toX = to[1] - '1', toY = to[0] - 'a';
            if (isValidMove(&game, fromX, fromY, toX, toY)) {
                makeMove(&game, fromX, fromY, toX, toY);
            } else {
                printf("Invalid move!\n");
            }
        } else {
            aiMove(&game);
        }
    }
    return 0;
}