//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

typedef struct {
    char board[SIZE][SIZE];
    int turn; // 1 for Player1, 2 for Player2
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) game->board[i][j] = PLAYER1;
                else if (i > 4) game->board[i][j] = PLAYER2;
                else game->board[i][j] = EMPTY;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->turn = 1;
}

void displayBoard(GameState *game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    char piece = game->board[start_x][start_y];
    if (game->board[end_x][end_y] != EMPTY) return 0;
    
    int dx = end_x - start_x;
    int dy = end_y - start_y;
    
    if (piece == PLAYER1) {
        if (dx == 1 && abs(dy) == 1) return 1; // Simple move
        if (dx == 2 && abs(dy) == 2 && game->board[start_x + 1][start_y + (dy > 0 ? 1 : -1)] == PLAYER2) 
            return 1; // Jump over Player2
    }
    
    if (piece == PLAYER2) {
        if (dx == -1 && abs(dy) == 1) return 1; // Simple move
        if (dx == -2 && abs(dy) == 2 && game->board[start_x - 1][start_y + (dy > 0 ? 1 : -1)] == PLAYER1) 
            return 1; // Jump over Player1
    }
    
    return 0;
}

void makeMove(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    char piece = game->board[start_x][start_y];
    game->board[end_x][end_y] = piece;
    game->board[start_x][start_y] = EMPTY;
    
    // Check if capturing
    if (abs(end_x - start_x) == 2) {
        int mid_x = (start_x + end_x) / 2;
        int mid_y = (start_y + end_y) / 2;
        game->board[mid_x][mid_y] = EMPTY;
    }
}

int checkWinner(GameState *game) {
    int player1_count = 0, player2_count = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1_count++;
            if (game->board[i][j] == PLAYER2) player2_count++;
        }
    if (player1_count == 0) return 2; // Player 2 wins
    if (player2_count == 0) return 1; // Player 1 wins
    return 0; // No winner yet
}

void playerTurn(GameState *game) {
    int start_x, start_y, end_x, end_y;
    char start_col, end_col;
    
    printf("Player %d's turn (%c). Enter move (e.g., 'A1 B2'): ", game->turn, game->turn == 1 ? PLAYER1 : PLAYER2);
    scanf(" %c%d %c%d", &start_col, &start_x, &end_col, &end_x);
    
    start_x--; // to adjust for array index
    end_x--; // to adjust for array index
    start_y = start_col - 'A';
    end_y = end_col - 'A';

    if (isValidMove(game, start_x, start_y, end_x, end_y)) {
        makeMove(game, start_x, start_y, end_x, end_y);
        game->turn = (game->turn == 1) ? 2 : 1; // switch turn
    } else {
        printf("Invalid move! Try again.\n");
        playerTurn(game); // repeat turn if invalid
    }
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    while (1) {
        displayBoard(&game);
        if (checkWinner(&game) > 0) {
            printf("Player %d wins!\n", checkWinner(&game));
            break;
        }
        playerTurn(&game);
    }
    
    return 0;
}