//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2, KING1, KING2 } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Game;

void initializeBoard(Game* game) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = PLAYER2;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER1;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(Game* game) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            switch (game->board[i][j]) {
                case EMPTY:
                    printf(". ");
                    break;
                case PLAYER1:
                    printf("A ");
                    break;
                case PLAYER2:
                    printf("B ");
                    break;
                case KING1:
                    printf("AT ");
                    break;
                case KING2:
                    printf("BT ");
                    break;
            }
        }
        printf("\n");
    }
}

int isValidMove(Game* game, int startX, int startY, int endX, int endY, Piece player) {
    int direction = player == PLAYER1 ? -1 : 1;
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (game->board[endX][endY] != EMPTY) return 0;

    if (startX + direction == endX && (startY + 1 == endY || startY - 1 == endY)) {
        return 1; // Regular move
    }
    if (startX + 2 * direction == endX && (startY + 2 == endY || startY - 2 == endY)) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (game->board[middleX][middleY] != EMPTY && game->board[middleX][middleY] != player) {
            return 1; // Jump move
        }
    }
    
    return 0;
}

void makeMove(Game* game, int startX, int startY, int endX, int endY, Piece player) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    // Check if a player should be crowned
    if ((player == PLAYER1 && endX == 0) || (player == PLAYER2 && endX == BOARD_SIZE - 1)) {
        game->board[endX][endY] = (player == PLAYER1) ? KING1 : KING2;
    }

    // Check for jumps
    if (abs(startX - endX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        game->board[middleX][middleY] = EMPTY; // Remove the jumped piece
    }
}

void playGame() {
    Game game;
    int startX, startY, endX, endY;
    char startCol, endCol;
    Piece currentPlayer = PLAYER1;

    initializeBoard(&game);
    
    while (1) {
        printBoard(&game);
        printf("Player %d's turn (input: startX startY endX endY): ", (currentPlayer == PLAYER1) ? 1 : 2);
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);
        
        startY = startCol - 'a';
        startX = BOARD_SIZE - startX;
        endY = endCol - 'a';
        endX = BOARD_SIZE - endX;

        if (isValidMove(&game, startX, startY, endX, endY, currentPlayer)) {
            makeMove(&game, startX, startY, endX, endY, currentPlayer);
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Medieval Checkers!\n");
    playGame();
    return 0;
}