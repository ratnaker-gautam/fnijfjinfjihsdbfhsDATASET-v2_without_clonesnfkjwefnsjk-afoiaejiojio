//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DICE_SIDES 6
#define BOARD_SIZE 10
#define PLAYERS 4

typedef struct {
    int position;
    int score;
} player_t;

typedef struct {
    int value;
    int owner;
} property_t;

void roll_dice(int *dice1, int *dice2) {
    *dice1 = rand() % DICE_SIDES + 1;
    *dice2 = rand() % DICE_SIDES + 1;
}

void move_player(player_t *player, int dice1, int dice2) {
    player->position = (player->position + dice1 + dice2) % BOARD_SIZE;
}

int get_property_owner(property_t *property) {
    return property->owner;
}

void set_property_owner(property_t *property, int player) {
    property->owner = player;
}

int main() {
    srand(time(NULL));

    player_t players[PLAYERS];
    property_t board[BOARD_SIZE];

    for (int i = 0; i < PLAYERS; i++) {
        players[i].position = 0;
        players[i].score = 0;
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].value = rand() % 100;
        board[i].owner = -1;
    }

    int current_player = 0;
    int dice1, dice2;

    while (1) {
        roll_dice(&dice1, &dice2);
        move_player(&players[current_player], dice1, dice2);

        int property_owner = get_property_owner(&board[players[current_player].position]);
        if (property_owner == -1) {
            set_property_owner(&board[players[current_player].position], current_player);
            players[current_player].score += board[players[current_player].position].value;
        } else if (property_owner != current_player) {
            players[current_player].score -= board[players[current_player].position].value;
            players[property_owner].score += board[players[current_player].position].value;
        }

        current_player = (current_player + 1) % PLAYERS;

        for (int i = 0; i < PLAYERS; i++) {
            printf("Player %d: Position %d, Score %d\n", i + 1, players[i].position, players[i].score);
        }

        if (players[current_player].score < 0) {
            printf("Player %d has gone bankrupt!\n", current_player + 1);
            break;
        }
    }

    int winner = -1;
    int max_score = -1;

    for (int i = 0; i < PLAYERS; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner = i;
        }
    }

    printf("Player %d wins with a score of %d!\n", winner + 1, max_score);

    return 0;
}