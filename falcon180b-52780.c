//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DICE_SIDES 6
#define DICE_NUM 2
#define MAX_PLAYERS 4

typedef struct {
    char name[20];
    int score;
    int turn;
} Player;

void init_players(Player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        players[i].turn = 0;
    }
}

void print_player_info(Player player) {
    printf("Name: %s\n", player.name);
    printf("Score: %d\n", player.score);
    printf("Turn: %d\n", player.turn);
}

int roll_dice() {
    return rand() % DICE_SIDES + 1;
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    init_players(players);

    int current_player = 0;
    int num_rounds = 0;

    while (1) {
        printf("Round %d\n", num_rounds + 1);

        for (int i = 0; i < DICE_NUM; i++) {
            printf("Player %s rolled: %d\n", players[current_player].name, roll_dice());
        }

        current_player = (current_player + 1) % MAX_PLAYERS;
        num_rounds++;

        if (num_rounds >= MAX_PLAYERS) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}