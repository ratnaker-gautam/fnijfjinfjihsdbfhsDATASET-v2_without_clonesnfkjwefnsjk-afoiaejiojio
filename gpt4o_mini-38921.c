//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} Game;

void initializeGame(Game *game) {
    // Clear the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i % 2) != (j % 2)) {
                if (i < 3) {
                    game->board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R'; // Red pieces
                } else {
                    game->board[i][j] = '.'; // Empty space
                }
            } else {
                game->board[i][j] = ' '; // Non-playable square
            }
        }
    }
    game->currentPlayer = 'R'; // Red starts first
}

void printBoard(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    // Logic to check whether the move is valid
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    
    if (game->board[endX][endY] != '.') return 0; // Destination must be empty
    
    int moveDir = (game->currentPlayer == 'R') ? 1 : -1;
    
    // Basic move validation
    if (endX - startX == moveDir && abs(endY - startY) == 1) return 1;
    
    // Capture move validation
    if (endX - startX == 2 * moveDir) {
        int midX = (endX + startX) / 2;
        int midY = (endY + startY) / 2;
        if (game->board[midX][midY] != '.' && game->board[midX][midY] != game->currentPlayer) {
            return 1;
        }
    }
    
    return 0;
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = '.';
    
    if (endX - startX == 2 || endX - startX == -2) {
        int midX = (endX + startX) / 2;
        int midY = (endY + startY) / 2;
        game->board[midX][midY] = '.'; // Remove the captured piece
    }
    
    // Change the current player
    game->currentPlayer = (game->currentPlayer == 'R') ? 'B' : 'R';
}

void getInput(char *input) {
    printf("Enter your move (e.g., 'a3 b4'): ");
    fgets(input, 100, stdin);
}

void parseMove(char *input, int *startX, int *startY, int *endX, int *endY) {
    char startCol, endCol;
    int startRow, endRow;
    sscanf(input, "%c%d %c%d", &startCol, &startRow, &endCol, &endRow);
    
    *startX = BOARD_SIZE - startRow;
    *startY = startCol - 'a';
    *endX = BOARD_SIZE - endRow;
    *endY = endCol - 'a';
}

int main() {
    Game game;
    initializeGame(&game);
    
    while (1) {
        printBoard(&game);
        char input[100];
        getInput(input);
        
        int startX, startY, endX, endY;
        parseMove(input, &startX, &startY, &endX, &endY);
        
        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
        } else {
            printf("Invalid move!\n");
        }
    }
    
    return 0;
}