//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 8
#define COLS 8
#define PIECES 6
#define SQUARE_SIZE 50

typedef struct {
    char name[20];
    int row, col;
    char color;
} piece_t;

typedef struct {
    piece_t pieces[ROWS][COLS];
    int turn;
    int winner;
} game_t;

void init_game(game_t *game) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            game->pieces[i][j].row = i;
            game->pieces[i][j].col = j;
            game->pieces[i][j].color = ' ';
        }
    }
    game->turn = 0;
    game->winner = 0;
}

void print_board(game_t *game) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c%c", game->pieces[i][j].color, (j < COLS - 1) ? "  " : "\n");
        }
    }
}

void make_move(game_t *game, int row, int col) {
    if (game->pieces[row][col].color == ' ') {
        game->pieces[row][col].color = 'X';
    } else {
        game->pieces[row][col].color = 'O';
    }
    game->turn++;
}

void check_winner(game_t *game) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (game->pieces[i][j].color == 'X' && game->pieces[i][j + 1].color == 'X' && game->pieces[i][j + 2].color == 'X') {
                game->winner = 'X';
                break;
            } else if (game->pieces[i][j].color == 'O' && game->pieces[i][j + 1].color == 'O' && game->pieces[i][j + 2].color == 'O') {
                game->winner = 'O';
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    game_t game;
    init_game(&game);

    while (1) {
        print_board(&game);
        char move = getchar();
        int row, col;
        if (move == 'A') {
            row = 0;
            col = 0;
        } else if (move == 'B') {
            row = 0;
            col = 1;
        } else if (move == 'C') {
            row = 0;
            col = 2;
        } else if (move == 'D') {
            row = 1;
            col = 0;
        } else if (move == 'E') {
            row = 1;
            col = 1;
        } else if (move == 'F') {
            row = 1;
            col = 2;
        } else {
            continue;
        }
        make_move(&game, row, col);
        check_winner(&game);
        if (game.winner != 0) {
            break;
        }
    }
    printf("Game Over! %c wins!\n", game.winner == 'X' ? 'X' : 'O');
    return 0;
}