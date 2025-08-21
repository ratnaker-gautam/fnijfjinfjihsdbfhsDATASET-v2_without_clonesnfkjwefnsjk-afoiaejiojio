//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    int currentTurn; // 0 for white, 1 for black
} Game;

// Function prototypes
void initializeGame(Game *game);
void printBoard(Game *game);
bool isValidMove(Game *game, int fromX, int fromY, int toX, int toY);
void movePiece(Game *game, int fromX, int fromY, int toX, int toY);
bool isCheckmate(Game *game);
void aiMakeMove(Game *game);
void getUserInput(Game *game);

int main() {
    Game game;
    initializeGame(&game);
    
    printf("Welcome to Creative Chess AI!\n");
    while (!isCheckmate(&game)) {
        printBoard(&game);
        if (game.currentTurn == 0) {
            getUserInput(&game);
        } else {
            aiMakeMove(&game);
        }
        game.currentTurn = !game.currentTurn; // Switch turns
    }

    printf("Checkmate! Game over.\n");
    return 0;
}

void initializeGame(Game *game) {
    char initialBoard[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = initialBoard[i][j];
        }
    }
    game->currentTurn = 0; // White starts first
}

void printBoard(Game *game) {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool isValidMove(Game *game, int fromX, int fromY, int toX, int toY) {
    char piece = game->board[fromX][fromY];
    if (piece == ' ') return false; // No piece to move
    if ((game->currentTurn == 0 && piece >= 'a') || (game->currentTurn == 1 && piece <= 'Z')) {
        return false; // Can't move opponent's piece
    }
    // Add basic validation rules check for specific pieces here
    return true; // Placeholder for now
}

void movePiece(Game *game, int fromX, int fromY, int toX, int toY) {
    game->board[toX][toY] = game->board[fromX][fromY];
    game->board[fromX][fromY] = ' ';
}

bool isCheckmate(Game *game) {
    // Placeholder: In a real implementation this would check for checkmate conditions
    return false; // Always continues to loop for now
}

void aiMakeMove(Game *game) {
    // Simple AI moves randomly
    int fromX, fromY, toX, toY;
    do {
        fromX = rand() % SIZE;
        fromY = rand() % SIZE;
        toX = rand() % SIZE;
        toY = rand() % SIZE;
    } while (!isValidMove(game, fromX, fromY, toX, toY));
    
    printf("AI moved from %d%d to %d%d\n", fromX + 1, fromY + 'a', toX + 1, toY + 'a');
    movePiece(game, fromX, fromY, toX, toY);
}

void getUserInput(Game *game) {
    char from[3], to[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", from, to);
    
    int fromX = from[1] - '1';
    int fromY = from[0] - 'a';
    int toX = to[1] - '1';
    int toY = to[0] - 'a';
    
    if (isValidMove(game, fromX, fromY, toX, toY)) {
        movePiece(game, fromX, fromY, toX, toY);
    } else {
        printf("Invalid move, try again.\n");
        getUserInput(game); // Prompt again for valid input
    }
}