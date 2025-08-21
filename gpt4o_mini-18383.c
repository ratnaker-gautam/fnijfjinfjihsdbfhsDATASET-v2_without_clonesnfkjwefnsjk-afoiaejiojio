//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef enum {EMPTY, RED, BLACK} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} Game;

void initializeGame(Game *g) {
    for(int r = 0; r < SIZE; r++) {
        for(int c = 0; c < SIZE; c++) {
            if (r < 3 && (r + c) % 2 != 0) {
                g->board[r][c] = RED;
            } else if (r > 4 && (r + c) % 2 != 0) {
                g->board[r][c] = BLACK;
            } else {
                g->board[r][c] = EMPTY;
            }
        }
    }
}

void printBoard(Game *g) {
    printf("\n");
    for(int r = 0; r < SIZE; r++) {
        for(int c = 0; c < SIZE; c++) {
            if (g->board[r][c] == RED) {
                printf(" R ");
            } else if (g->board[r][c] == BLACK) {
                printf(" B ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int isValidMove(Game *g, int r1, int c1, int r2, int c2) {
    if (g->board[r1][c1] == EMPTY || g->board[r2][c2] != EMPTY) return 0;
    if ((g->board[r1][c1] == RED && r2 > r1) || (g->board[r1][c1] == BLACK && r2 < r1)) return 0;

    if (abs(r2 - r1) == 1 && abs(c2 - c1) == 1) {
        return 1;
    }
    
    if (abs(r2 - r1) == 2 && abs(c2 - c1) == 2) {
        int rJump = (r1 + r2) / 2;
        int cJump = (c1 + c2) / 2;
        if (g->board[rJump][cJump] != EMPTY && g->board[rJump][cJump] != g->board[r1][c1]) {
            return 1;
        }
    }
    
    return 0;
}

void movePiece(Game *g, int r1, int c1, int r2, int c2) {
    g->board[r2][c2] = g->board[r1][c1];
    g->board[r1][c1] = EMPTY;

    if(abs(r2 - r1) == 2) {
        int rJump = (r1 + r2) / 2;
        int cJump = (c1 + c2) / 2;
        g->board[rJump][cJump] = EMPTY;
    }
}

int isGameOver(Game *g) {
    int redCount = 0, blackCount = 0;

    for(int r = 0; r < SIZE; r++) {
        for(int c = 0; c < SIZE; c++) {
            if(g->board[r][c] == RED) redCount++;
            if(g->board[r][c] == BLACK) blackCount++;
        }
    }

    return redCount == 0 || blackCount == 0;
}

void playGame() {
    Game game;
    initializeGame(&game);
    
    int r1, c1, r2, c2;
    char turn = 'R';
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Turn: %c\n", turn);
        printf("Enter move (row1 col1 row2 col2): ");
        
        scanf("%d %d %d %d", &r1, &c1, &r2, &c2);
        
        if (isValidMove(&game, r1, c1, r2, c2)) {
            movePiece(&game, r1, c1, r2, c2);
            turn = (turn == 'R') ? 'B' : 'R';
        } else {
            printf("Invalid Move! Alas, dear friend!\n");
        }
    }

    printf("The game is over, and alas, no more pieces remain!\n");
}

int main() {
    printf("Welcome to the Game of Checkers, a tale of strategy and fate!\n");
    playGame();
    return 0;
}