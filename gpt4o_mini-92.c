//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER_1 'X'
#define PLAYER_2 'O'
#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} CheckersGame;

void initializeBoard(CheckersGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = PLAYER_2;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER_1;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->currentPlayer = PLAYER_1;
}

void printBoard(CheckersGame *game) {
    printf("  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c|", game->board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isValidMove(CheckersGame *game, int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (game->board[startX][startY] != game->currentPlayer) return 0; 
    if (game->board[endX][endY] != EMPTY) return 0; 

    int dx = endX - startX;
    int dy = endY - startY;
    if (abs(dx) == 1 && abs(dy) == 1) return 1; // Normal move
    if (abs(dx) == 2 && abs(dy) == 2) { // Jump move
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (game->board[middleX][middleY] != EMPTY &&
            game->board[middleX][middleY] != game->currentPlayer) {
            return 1; // valid jump
        }
    }
    return 0;
}

void makeMove(CheckersGame *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    // Handle jump
    if (abs(endX - startX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        game->board[middleX][middleY] = EMPTY;
    }
}

void switchPlayer(CheckersGame *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER_1) ? PLAYER_2 : PLAYER_1;
}

int main() {
    CheckersGame game;
    initializeBoard(&game);
    char colInput;
    int rowInput;

    while (1) {
        printBoard(&game);
        printf("Player %c, enter your move (e.g., A2 B3) or 'exit' to quit: ", game.currentPlayer);
        
        char input[10];
        fgets(input, sizeof(input), stdin);
        
        if (strncasecmp(input, "exit", 4) == 0) {
            break;
        }
        
        if (sscanf(input, "%c%d %c%d", &colInput, &rowInput, &colInput, &rowInput) != 4) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        int startX = rowInput - 1;
        int startY = colInput - 'A';
        int endX = rowInput - 1; // to be modified by the second input
        int endY = colInput - 'A'; // to be modified by the second input
        
        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    printf("Game over.\n");
    return 0;
}