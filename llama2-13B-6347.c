//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define PIECES_PER_PLAYER 5

typedef struct {
    int row;
    int col;
} piece_t;

typedef struct {
    piece_t pieces[PIECES_PER_PLAYER];
    int score;
} player_t;

typedef struct {
    player_t players[2];
    int game_state;
} game_t;

#define GAME_OVER 0
#define GAME_IN_PROGRESS 1

game_t game;

void init_game(void);
void print_game_state(void);
void make_move(int player, int row, int col);
void check_game_over(void);

int main(void) {
    srand(time(NULL));

    init_game();

    while (game.game_state == GAME_IN_PROGRESS) {
        print_game_state();
        make_move(0, rand() % TABLE_ROWS, rand() % TABLE_COLS);
        check_game_over();
    }

    return 0;
}

void init_game(void) {
    int i;

    for (i = 0; i < 2; i++) {
        game.players[i].score = 0;
        for (int j = 0; j < PIECES_PER_PLAYER; j++) {
            game.players[i].pieces[j].row = -1;
            game.players[i].pieces[j].col = -1;
        }
    }

    game.game_state = GAME_IN_PROGRESS;
}

void print_game_state(void) {
    int i;

    printf("Game State: ");

    for (i = 0; i < 2; i++) {
        printf("Player %d: ", i + 1);

        for (int j = 0; j < PIECES_PER_PLAYER; j++) {
            if (game.players[i].pieces[j].row != -1) {
                printf("Piece %d: (%d, %d)\n", j + 1, game.players[i].pieces[j].row, game.players[i].pieces[j].col);
            }
        }
    }

    printf("\n");
}

void make_move(int player, int row, int col) {
    int i;

    for (i = 0; i < PIECES_PER_PLAYER; i++) {
        if (game.players[player].pieces[i].row == -1) {
            game.players[player].pieces[i].row = row;
            game.players[player].pieces[i].col = col;
            break;
        }
    }
}

void check_game_over(void) {
    int i;
    int winning_player = -1;
    int winning_piece = -1;

    for (i = 0; i < 2; i++) {
        if (game.players[i].score == 10) {
            winning_player = i;
            break;
        }
    }

    if (winning_player != -1) {
        for (int j = 0; j < PIECES_PER_PLAYER; j++) {
            if (game.players[winning_player].pieces[j].row != -1) {
                winning_piece = j + 1;
                break;
            }
        }

        game.game_state = GAME_OVER;
        game.players[winning_player].score = 10;
        printf("Player %d wins! (%d, %d)\n", winning_player + 1, winning_piece, game.players[winning_player].pieces[winning_piece - 1].row);
    } else {
        game.game_state = GAME_OVER;
        printf("Game over! No winner.\n");
    }
}