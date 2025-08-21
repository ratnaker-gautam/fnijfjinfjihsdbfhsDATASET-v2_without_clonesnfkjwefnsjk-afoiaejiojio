//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 8
#define COLS 8
#define WHITE 1
#define BLACK 2

typedef struct {
    char board[ROWS][COLS];
    int player;
    int moves;
} game;

void print_board(game* game) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

void play_move(game* game, int row, int col) {
    if (game->board[row][col]!= '.') {
        printf("Invalid move!\n");
        return;
    }
    game->board[row][col] = 'W';
    game->player = WHITE;
    game->moves++;
}

void undo_move(game* game) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (game->board[i][j] == 'W') {
                game->board[i][j] = '.';
                game->player = BLACK;
                game->moves--;
            }
        }
    }
}

int main() {
    game game_state;
    game_state.board[0][0] = 'B';
    game_state.player = BLACK;
    game_state.moves = 0;

    print_board(&game_state);

    while (true) {
        int row, col;
        printf("Enter row (1-8): ");
        scanf("%d", &row);
        if (row < 1 || row > ROWS) {
            printf("Invalid row!\n");
            continue;
        }
        printf("Enter column (1-8): ");
        scanf("%d", &col);
        if (col < 1 || col > COLS) {
            printf("Invalid column!\n");
            continue;
        }
        play_move(&game_state, row - 1, col - 1);
        print_board(&game_state);
        printf("Number of moves: %d\n", game_state.moves);
        if (game_state.moves >= 32) {
            printf("Black wins!\n");
            break;
        }
        printf("Enter 'u' to undo the last move, anything else to continue: ");
        char c;
        scanf(" %c", &c);
        if (c == 'u') {
            undo_move(&game_state);
            continue;
        }
    }
    return 0;
}