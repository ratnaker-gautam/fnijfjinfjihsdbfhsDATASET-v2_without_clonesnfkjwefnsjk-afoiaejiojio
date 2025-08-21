//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char player1;
    char player2;
    char currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            game->board[i][j] = ' ';
        }
    }

    for(int i = 0; i < SIZE; i+=2) {
        game->board[0][i] = 'X';
        game->board[1][i+1] = 'X';
        game->board[2][i] = 'X';
        
        game->board[SIZE-1][i+1] = 'O';
        game->board[SIZE-2][i] = 'O';
        game->board[SIZE-3][i+1] = 'O';
    }
    
    game->player1 = 'X';
    game->player2 = 'O';
    game->currentPlayer = game->player1;
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0; // Out of bounds
    if (game->board[endX][endY] != ' ') return 0; // Not an empty square

    int dx = endX - startX;
    int dy = endY - startY;

    if (game->currentPlayer == 'X' && dx == -1 && (dy == -1 || dy == 1)) return 1; // Forward move for Player 1
    if (game->currentPlayer == 'O' && dx == 1 && (dy == -1 || dy == 1)) return 1; // Forward move for Player 2

    // Check for capturing moves
    if (abs(dx) == 2 && abs(dy) == 2) {
        int midX = startX + dx / 2;
        int midY = startY + dy / 2;
        if (game->board[midX][midY] != ' ' && game->board[midX][midY] != game->currentPlayer) {
            return 1; // Valid capture
        }
    }
    return 0;
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = ' ';
    
    // Handle capturing
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = ' '; // Remove captured piece
    }
}

void switchPlayer(Game *game) {
    if (game->currentPlayer == game->player1) {
        game->currentPlayer = game->player2;
    } else {
        game->currentPlayer = game->player1;
    }
}

int main() {
    Game game;
    initializeBoard(&game);
    char input[5];
    while (1) {
        printBoard(&game);
        printf("Player %c, enter your move (e.g., 'A3 B4'): ", game.currentPlayer);
        fgets(input, sizeof(input), stdin);

        int startX = SIZE - (input[1] - '0');
        int startY = input[0] - 'A';
        int endX = SIZE - (input[4] - '0');
        int endY = input[3] - 'A';

        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move, please try again!\n");
        }
    }
    return 0;
}