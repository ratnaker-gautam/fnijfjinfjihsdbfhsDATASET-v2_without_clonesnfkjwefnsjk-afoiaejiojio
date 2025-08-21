//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10
#define DICE_SIDES 6
#define NUM_PLAYERS 4

typedef struct {
    int position;
    int score;
} Player;

typedef struct {
    Player players[NUM_PLAYERS];
    int current_player;
    int winner;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        game->players[i].position = 0;
        game->players[i].score = 0;
    }
    game->current_player = 0;
    game->winner = -1;
}

void roll_dice(int *dice1, int *dice2) {
    *dice1 = rand() % DICE_SIDES + 1;
    *dice2 = rand() % DICE_SIDES + 1;
}

void move_player(Game *game, int player_index, int dice1, int dice2) {
    int new_position = game->players[player_index].position + dice1 + dice2;
    if (new_position >= TABLE_SIZE) {
        new_position -= TABLE_SIZE;
    }
    game->players[player_index].position = new_position;
}

void update_score(Game *game, int player_index) {
    int score = game->players[player_index].score;
    switch (game->players[player_index].position) {
        case 0:
            score += 100;
            break;
        case 5:
            score += 50;
            break;
        case 8:
            score += 25;
            break;
    }
    game->players[player_index].score = score;
}

void check_winner(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (game->players[i].score >= 1000) {
            game->winner = i;
            break;
        }
    }
}

void next_player(Game *game) {
    game->current_player = (game->current_player + 1) % NUM_PLAYERS;
}

void print_game_state(Game *game) {
    printf("Player Positions:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: Position %d, Score %d\n", i, game->players[i].position, game->players[i].score);
    }
    printf("Current Player: Player %d\n", game->current_player);
    if (game->winner != -1) {
        printf("Winner: Player %d\n", game->winner);
    }
}

int main() {
    srand(time(NULL));

    Game game;
    init_game(&game);

    while (game.winner == -1) {
        int dice1, dice2;
        roll_dice(&dice1, &dice2);
        printf("Player %d rolled %d and %d\n", game.current_player, dice1, dice2);
        move_player(&game, game.current_player, dice1, dice2);
        update_score(&game, game.current_player);
        check_winner(&game);
        next_player(&game);
        print_game_state(&game);
    }

    return 0;
}