//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game* game) {
    for(int r = 0; r < BOARD_SIZE; r++) {
        for(int c = 0; c < BOARD_SIZE; c++) {
            if ((r + c) % 2 == 1) { // Checkered pattern
                if (r < 3) {
                    game->board[r][c] = 'B'; // Black pieces
                } else if (r > 4) {
                    game->board[r][c] = 'R'; // Red pieces
                } else {
                    game->board[r][c] = '.'; // Empty
                }
            } else {
                game->board[r][c] = ' '; // Non-playable space
            }
        }
    }
    game->currentPlayer = 'R'; // Red starts
}

void printBoard(const Game* game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for(int r = 0; r < BOARD_SIZE; r++) {
        printf("%d ", r);
        for(int c = 0; c < BOARD_SIZE; c++) {
            printf("%c ", game->board[r][c]);
        }
        printf("\n");
    }
    printf("Current Player: %c\n", game->currentPlayer);
}

int isValidMove(const Game* game, int startX, int startY, int endX, int endY) {
    if(endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE)
        return 0;

    if(game->board[endX][endY] != '.' ||
       (game->board[startX][startY] != game->currentPlayer &&
        game->board[startX][startY] != (game->currentPlayer == 'R' ? 'R' : 'B'))) {
        return 0;
    }

    if(abs(endX - startX) == 1 && abs(endY - startY) == 1)
        return 1; // Regular move
    
    if(abs(endX - startX) == 2 && abs(endY - startY) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        return (game->board[middleX][middleY] != '.' &&
                game->board[middleX][middleY] != game->currentPlayer);
    }

    return 0; // Invalid move
}

void makeMove(Game* game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = '.';

    if(abs(endX - startX) == 2) { // Capture
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        game->board[middleX][middleY] = '.';
    }
}

int hasValidMoves(const Game* game) {
    for(int r = 0; r < BOARD_SIZE; r++) {
        for(int c = 0; c < BOARD_SIZE; c++) {
            if(game->board[r][c] == game->currentPlayer) {
                for(int dr = -2; dr <= 2; dr++) {
                    for(int dc = -2; dc <= 2; dc++) {
                        if(isValidMove(game, r, c, r + dr, c + dc))
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void switchPlayer(Game* game) {
    game->currentPlayer = (game->currentPlayer == 'R') ? 'B' : 'R';
}

int main() {
    Game game;
    initializeBoard(&game);

    while(hasValidMoves(&game)) {
        printBoard(&game);
        int startX, startY, endX, endY;

        printf("Player %c, enter your move (start_row start_col end_row end_col): ", game.currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if(isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printf("No valid moves available! Player %c wins!\n", game.currentPlayer == 'R' ? 'B' : 'R');
    return 0;
}