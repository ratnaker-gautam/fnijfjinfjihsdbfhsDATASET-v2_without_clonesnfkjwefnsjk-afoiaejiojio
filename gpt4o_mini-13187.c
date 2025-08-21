//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} Game;

void initializeBoard(Game* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R'; // Red pieces
                } else {
                    game->board[i][j] = '.';
                }
            } else {
                game->board[i][j] = ' ';
            }
        }
    }
}

void printBoard(const Game* game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game* game, int startRow, int startCol, int endRow, int endCol) {
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0; // Out of bounds
    }
    if (game->board[endRow][endCol] != '.') {
        return 0; // Target square must be empty
    }
    if ((startRow + startCol) % 2 == 0 || (endRow + endCol) % 2 == 0) {
        return 0; // Must move on dark squares
    }
    
    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;

    // Check for regular move
    if (abs(rowDiff) == 1 && abs(colDiff) == 1) {
        return 1;
    }
    // Check for capture move
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int capturedRow = (startRow + endRow) / 2;
        int capturedCol = (startCol + endCol) / 2;
        return (game->board[capturedRow][capturedCol] == 'R' && game->board[startRow][startCol] == 'B') ||
               (game->board[capturedRow][capturedCol] == 'B' && game->board[startRow][startCol] == 'R');
    }
    return 0;
}

void movePiece(Game* game, int startRow, int startCol, int endRow, int endCol) {
    char piece = game->board[startRow][startCol];
    game->board[startRow][startCol] = '.';
    game->board[endRow][endCol] = piece;

    // Check for capture and remove the opponent's piece
    if (abs(endRow - startRow) == 2 && abs(endCol - startCol) == 2) {
        int capturedRow = (startRow + endRow) / 2;
        int capturedCol = (startCol + endCol) / 2;
        game->board[capturedRow][capturedCol] = '.';
    }
}

int main() {
    Game game;
    initializeBoard(&game);
    int startRow, startCol, endRow, endCol;
    char colNames[] = "abcdefgh";
    int playerTurn = 0; // 0 for Black, 1 for Red

    while (1) {
        printBoard(&game);
        printf("Player %d's turn (%s): Enter move (e.g., 'a3 b4'): ", playerTurn + 1,
               playerTurn == 0 ? "Black" : "Red");
        
        char start[3], end[3];
        scanf("%s %s", start, end);

        startRow = start[1] - '1';
        startCol = start[0] - 'a';
        endRow = end[1] - '1';
        endCol = end[0] - 'a';

        if (!isValidMove(&game, startRow, startCol, endRow, endCol)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        movePiece(&game, startRow, startCol, endRow, endCol);
        playerTurn = 1 - playerTurn; // Switch player
    }

    return 0;
}