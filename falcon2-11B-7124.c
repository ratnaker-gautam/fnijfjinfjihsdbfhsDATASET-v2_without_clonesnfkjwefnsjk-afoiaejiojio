//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 8
#define NUM_COLS 8

typedef struct {
    char board[NUM_ROWS][NUM_COLS];
    int turn;
} Game;

void print_board(Game* game) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%c", game->board[i][j]);
        }
        printf("\n");
    }
}

void player_turn(Game* game, int row, int col) {
    if (game->board[row][col]!= '.') {
        printf("Invalid move!\n");
        return;
    }

    game->board[row][col] = 'X';
    game->turn =!game->turn;
}

void cpu_turn(Game* game, int row, int col) {
    // TODO: Implement the AI for the CPU player
}

void move(Game* game, int row, int col) {
    if (game->turn) {
        player_turn(game, row, col);
    } else {
        cpu_turn(game, row, col);
    }
}

int main() {
    Game game;
    srand(time(NULL));

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            game.board[i][j] = '.';
        }
    }

    game.turn = 0;

    printf("Welcome to Checkers!\n");
    print_board(&game);

    while (game.board[0][0]!= '.') {
        int row, col;
        printf("Enter row and column for your move: ");
        scanf("%d %d", &row, &col);

        move(&game, row, col);
        print_board(&game);

        if (game.turn) {
            printf("Player's turn.\n");
        } else {
            printf("CPU's turn.\n");
        }
    }

    printf("Game over!\n");
    print_board(&game);

    return 0;
}