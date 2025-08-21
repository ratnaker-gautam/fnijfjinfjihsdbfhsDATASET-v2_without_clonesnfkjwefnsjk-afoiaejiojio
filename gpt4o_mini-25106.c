//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, RED, BLACK } Piece;
typedef enum { RED_PLAYER, BLACK_PLAYER } Player;

typedef struct {
    Piece board[SIZE][SIZE];
} GameState;

void initializeBoard(GameState* game) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            game->board[i][j] = EMPTY;
        }
    }
    for (int i = 0; i < SIZE; i += 2) {
        game->board[0][i] = BLACK;
        game->board[1][i + 1] = BLACK;
        game->board[2][i] = BLACK;
        game->board[5][i + 1] = RED;
        game->board[6][i] = RED;
        game->board[7][i + 1] = RED;
    }
}

void printBoard(GameState game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; ++i) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; ++j) {
            switch (game.board[i][j]) {
                case EMPTY: printf(". "); break;
                case RED: printf("R "); break;
                case BLACK: printf("B "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isMoveValid(GameState game, int srcX, int srcY, int destX, int destY, Player player) {
    if (srcX < 0 || srcX >= SIZE || srcY < 0 || srcY >= SIZE ||
        destX < 0 || destX >= SIZE || destY < 0 || destY >= SIZE) {
        return false;
    }
    if (game.board[srcX][srcY] == EMPTY || (game.board[srcX][srcY] == RED && player == BLACK_PLAYER) ||
        (game.board[srcX][srcY] == BLACK && player == RED_PLAYER)) {
        return false;
    }
    // Check if destination is empty
    if (game.board[destX][destY] != EMPTY) {
        return false;
    }
    
    int direction = (player == RED_PLAYER) ? 1 : -1;
    
    // Check if the move is a normal move
    if (destX - srcX == direction && abs(destY - srcY) == 1) {
        return true;
    }
    
    // Check if the move is a capture
    if (destX - srcX == direction * 2 && abs(destY - srcY) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        if ((game.board[midX][midY] == (player == RED_PLAYER ? BLACK : RED))) {
            return true;
        }
    }
    
    return false;
}

void makeMove(GameState* game, int srcX, int srcY, int destX, int destY, Player player) {
    Piece movingPiece = game->board[srcX][srcY];
    game->board[destX][destY] = movingPiece;
    game->board[srcX][srcY] = EMPTY;

    // Check for capture
    if (abs(destX - srcX) == 2 && abs(destY - srcY) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        game->board[midX][midY] = EMPTY; // Remove captured piece
    }
}

Player switchPlayer(Player current) {
    return (current == RED_PLAYER) ? BLACK_PLAYER : RED_PLAYER;
}

bool hasLegalMoves(GameState game, Player player) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if ((player == RED_PLAYER && game.board[i][j] == RED) ||
                (player == BLACK_PLAYER && game.board[i][j] == BLACK)) {
                // Check possible moves
                if (isMoveValid(game, i, j, i + 1, j - 1, player) || 
                    isMoveValid(game, i, j, i + 1, j + 1, player) ||
                    isMoveValid(game, i, j, i + 2, j - 2, player) ||
                    isMoveValid(game, i, j, i + 2, j + 2, player)) {
                    return true;
                }
            }
        }
    }
    return false;
}

int main() {
    GameState game;
    initializeBoard(&game);
    Player currentPlayer = RED_PLAYER;
    int srcX, srcY, destX, destY;

    while (true) {
        printBoard(game);
        printf("Player %s's turn (Enter move as 'A1-B2'): ", (currentPlayer == RED_PLAYER) ? "RED" : "BLACK");
        char move[6];
        fgets(move, sizeof(move), stdin);

        // Parse the input
        srcX = SIZE - (move[1] - '0');
        srcY = move[0] - 'A';
        destX = SIZE - (move[4] - '0');
        destY = move[3] - 'A';

        if (isMoveValid(game, srcX, srcY, destX, destY, currentPlayer)) {
            makeMove(&game, srcX, srcY, destX, destY, currentPlayer);
            if (!hasLegalMoves(game, currentPlayer)) {
                printf("Player %s has no legal moves. Game Over!\n", (currentPlayer == RED_PLAYER) ? "RED" : "BLACK");
                break;
            }
            currentPlayer = switchPlayer(currentPlayer);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}