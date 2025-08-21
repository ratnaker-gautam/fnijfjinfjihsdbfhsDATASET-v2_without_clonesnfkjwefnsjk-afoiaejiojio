//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) game->board[i][j] = 'B'; // Black pieces
                else if (i > 4) game->board[i][j] = 'R'; // Red pieces
                else game->board[i][j] = ' '; // Empty squares
            } else {
                game->board[i][j] = ' '; // No pieces on white squares
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    char movingPiece = game->board[startRow][startCol];
    if (movingPiece == ' ') return 0;
    
    int rowDiff = abs(endRow - startRow);
    int colDiff = abs(endCol - startCol);
    
    // Check if move is diagonal and within bounds
    if (rowDiff == 1 && colDiff == 1 && game->board[endRow][endCol] == ' ') {
        return 1;
    }
    
    // Check if there is a jump possible
    if (rowDiff == 2 && colDiff == 2) {
        int jumpedRow = (startRow + endRow) / 2;
        int jumpedCol = (startCol + endCol) / 2;
        return (game->board[jumpedRow][jumpedCol] != ' ' && game->board[jumpedRow][jumpedCol] != movingPiece);
    }
    
    return 0;
}

void makeMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = ' ';
    
    // Check for jumping and remove jumped piece
    if (abs(endRow - startRow) == 2) {
        int jumpedRow = (startRow + endRow) / 2;
        int jumpedCol = (startCol + endCol) / 2;
        game->board[jumpedRow][jumpedCol] = ' ';
    }
}

int main() {
    Game game;
    initializeBoard(&game);
    printBoard(&game);
    
    char player = 'R';
    char input[5];
    
    while (1) {
        printf("Player %c's turn, enter move (e.g., b6-a5): ", player);
        scanf("%s", input);
        
        int startRow = SIZE - (input[1] - '0');
        int startCol = input[0] - 'a';
        int endRow = SIZE - (input[4] - '0');
        int endCol = input[3] - 'a';
        
        if (isValidMove(&game, startRow, startCol, endRow, endCol)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            printBoard(&game);
            player = (player == 'R') ? 'B' : 'R'; // Switch player
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
    
    return 0;
}