//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY '-'

typedef struct {
    char board[SIZE][SIZE];
    char turn; // 'W' for white, 'B' for black
} GameState;

void initGame(GameState *game) {
    char initialBoard[SIZE][SIZE] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };
    
    memcpy(game->board, initialBoard, sizeof(initialBoard));
    game->turn = 'W'; // White starts
}

void printBoard(GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; ++i) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = game->board[fromRow][fromCol];
    
    if (piece == EMPTY || (game->turn == 'W' && piece >= 'a') || (game->turn == 'B' && piece <= 'Z'))
        return 0; // Invalid piece or wrong turn

    // For now, we'll just allow any move within bounds
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE)
        return 0;

    return 1; // Move is considered valid
}

void makeMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = EMPTY;
    game->turn = (game->turn == 'W') ? 'B' : 'W'; // Change turn
}

void playGame() {
    GameState game;
    initGame(&game);
    int fromRow, fromCol, toRow, toCol;
    char input[5];

    while (1) {
        printBoard(&game);
        printf("Turn: %c. Enter move (e.g., e2 e4): ", game.turn);
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, " %c%d %c%d", &fromCol, &fromRow, &toCol, &toRow) != 4)
            continue;

        fromCol -= 'a'; fromRow = SIZE - fromRow; // Adjust indices
        toCol -= 'a'; toRow = SIZE - toRow;
        
        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}