//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define WHITE 1
#define BLACK 2

typedef struct {
    char board[SIZE][SIZE];
    int turn;
} GameState;

void initializeBoard(GameState *game) {
    const char *initialSetup[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    memcpy(game->board, initialSetup, sizeof(initialSetup));
    game->turn = WHITE;
}

void printBoard(const GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j] == '.' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
    printf("Current Turn: %s\n", game->turn == WHITE ? "White" : "Black");
}

bool isValidMove(GameState *game, int sx, int sy, int dx, int dy) {
    char piece = game->board[sx][sy];
    char target = game->board[dx][dy];

    // Check for out-of-bounds
    if (dx < 0 || dx >= SIZE || dy < 0 || dy >= SIZE) return false;

    // Check if the move is to a friendly piece
    if ((piece >= 'A' && piece <= 'Z' && target >= 'A' && target <= 'Z') ||
        (piece >= 'a' && piece <= 'z' && target >= 'a' && target <= 'z')) {
        return false;
    }

    // Basic movement rule (not complete, but serves as a skeleton)
    switch (piece) {
        case 'P':
            if (sx - dx == 1 && sy == dy && target == '.') return true;  // White
            if (sx - dx == 1 && abs(sy - dy) == 1 && target >= 'a' && target <= 'z') return true; // Capture
            break;
        case 'p':
            if (dx - sx == 1 && sy == dy && target == '.') return true;  // Black
            if (dx - sx == 1 && abs(sy - dy) == 1 && target >= 'A' && target <= 'Z') return true; // Capture
            break;
        // Other pieces can be added in a similar manner
    }
    return false;
}

void makeMove(GameState *game, int sx, int sy, int dx, int dy) {
    game->board[dx][dy] = game->board[sx][sy]; // Move the piece
    game->board[sx][sy] = '.'; // Empty the origin
    game->turn = (game->turn == WHITE) ? BLACK : WHITE; // Change turn
}

void playGame() {
    GameState game;
    initializeBoard(&game);
    
    printBoard(&game);
    
    while (true) {
        char move[5];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        
        // Parse input
        int sx = SIZE - (move[1] - '0');
        int sy = move[0] - 'a';
        int dx = SIZE - (move[4] - '0');
        int dy = move[3] - 'a';

        if (isValidMove(&game, sx, sy, dx, dy)) {
            makeMove(&game, sx, sy, dx, dy);
            printBoard(&game);
        } else {
            printf("Invalid Move. Please try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}