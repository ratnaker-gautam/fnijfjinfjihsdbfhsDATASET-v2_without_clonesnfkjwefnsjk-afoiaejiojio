//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} CheckersGame;

// Function declarations
void initializeBoard(CheckersGame *game);
void displayBoard(CheckersGame *game);
int isValidMove(CheckersGame *game, int startRow, int startCol, int endRow, int endCol, char player);
void makeMove(CheckersGame *game, int startRow, int startCol, int endRow, int endCol);
int isGameOver(CheckersGame *game);
void playGame(CheckersGame *game);

int main() {
    CheckersGame game;
    initializeBoard(&game);
    playGame(&game);
    return 0;
}

void initializeBoard(CheckersGame *game) {
    // Set up the initial position of the pieces
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                game->board[i][j] = 'B'; // Black pieces
            } else if ((i + j) % 2 != 0 && i > 4) {
                game->board[i][j] = 'R'; // Red pieces
            } else {
                game->board[i][j] = '.'; // Empty
            }
        }
    }
}

void displayBoard(CheckersGame *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(CheckersGame *game, int startRow, int startCol, int endRow, int endCol, char player) {
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0; // Out of bounds
    }
    if (game->board[startRow][startCol] != player || game->board[endRow][endCol] != '.') {
        return 0; // Invalid start piece or end position not empty
    }
    
    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    
    // Check for simple move
    if (abs(rowDiff) == 1 && abs(colDiff) == 1) {
        return 1;
    }
    
    // Check for capturing move
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int jumpRow = (startRow + endRow) / 2;
        int jumpCol = (startCol + endCol) / 2;
        if (game->board[jumpRow][jumpCol] != '.' && game->board[jumpRow][jumpCol] != player) {
            return 1;
        }
    }
    
    return 0; // Not a valid move
}

void makeMove(CheckersGame *game, int startRow, int startCol, int endRow, int endCol) {
    char player = game->board[startRow][startCol];
    game->board[endRow][endCol] = player; // Move piece
    game->board[startRow][startCol] = '.'; // Empty the original spot
    
    // Check for a capture
    if (abs(endRow - startRow) == 2) {
        int jumpRow = (startRow + endRow) / 2;
        int jumpCol = (startCol + endCol) / 2;
        game->board[jumpRow][jumpCol] = '.'; // Remove captured piece
    }
}

int isGameOver(CheckersGame *game) {
    int redCount = 0, blackCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == 'R') redCount++;
            if (game->board[i][j] == 'B') blackCount++;
        }
    }
    return (redCount == 0 || blackCount == 0);
}

void playGame(CheckersGame *game) {
    int turn = 0; // 0 for red, 1 for black
    char players[2] = {'R', 'B'};
    
    while (!isGameOver(game)) {
        displayBoard(game);
        int startRow, startCol, endRow, endCol;
        
        printf("Player %c, enter your move (startRow startCol endRow endCol): ", players[turn]);
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);
        startRow--;
        startCol--;
        endRow--;
        endCol--;
        
        if (isValidMove(game, startRow, startCol, endRow, endCol, players[turn])) {
            makeMove(game, startRow, startCol, endRow, endCol);
            turn = 1 - turn; // Switch turns
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    
    printf("Game Over! Player %c wins!\n", players[1 - turn]);
}