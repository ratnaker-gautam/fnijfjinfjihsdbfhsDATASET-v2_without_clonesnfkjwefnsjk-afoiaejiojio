//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    char player;
} Game;

void initGame(Game *game) {
    // Initialize empty board
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    // Place pieces
    game->board[0][0] = game->board[0][7] = ROOK;
    game->board[0][1] = game->board[0][6] = KNIGHT;
    game->board[0][2] = game->board[0][5] = BISHOP;
    game->board[0][3] = QUEEN;
    game->board[0][4] = KING;
    for(int j = 0; j < SIZE; j++) {
        game->board[1][j] = PAWN;
    }

    game->player = 'W'; // White starts
}

void printBoard(Game *game) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            char piece = ' ';
            switch (game->board[i][j]) {
                case ROOK: piece = 'R'; break;
                case KNIGHT: piece = 'N'; break;
                case BISHOP: piece = 'B'; break;
                case QUEEN: piece = 'Q'; break;
                case KING: piece = 'K'; break;
                case PAWN: piece = 'P'; break;
                default: break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
}

bool isValidMove(Game *game, int x1, int y1, int x2, int y2) {
    // Basic validation logic (to be expanded)
    if(x2 < 0 || y2 < 0 || x2 >= SIZE || y2 >= SIZE) {
        return false;
    }
    if(game->board[x1][y1] == EMPTY || (game->board[x2][y2] != EMPTY && game->player == 'W')) {
        return false;
    }
    // More rules can be added here
    return true;
}

void makeMove(Game *game, int x1, int y1, int x2, int y2) {
    if(isValidMove(game, x1, y1, x2, y2)) {
        game->board[x2][y2] = game->board[x1][y1];
        game->board[x1][y1] = EMPTY;
        game->player = (game->player == 'W') ? 'B' : 'W'; // Toggle player
    } else {
        printf("Invalid move!\n");
    }
}

void aiMove(Game *game) {
    // Simplistic AI that randomly moves a piece
    printf("AI is thinking...\n");
    int x1, y1, x2, y2;
    do {
        x1 = rand() % SIZE;
        y1 = rand() % SIZE;
        x2 = rand() % SIZE;
        y2 = rand() % SIZE;
    } while(!isValidMove(game, x1, y1, x2, y2));
    
    makeMove(game, x1, y1, x2, y2);
}

int main() {
    Game game;
    initGame(&game);
    printBoard(&game);

    while(true) {
        int x1, y1, x2, y2;
        printf("Enter your move (x1 y1 x2 y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        makeMove(&game, x1, y1, x2, y2);
        printBoard(&game);
        
        // AI's turn
        aiMove(&game);
        printBoard(&game);
    }
    
    return 0;
}