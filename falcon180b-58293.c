//Falcon-180B DATASET v1.0 Category: Table Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 5

struct player {
    char name[20];
    int score;
    int id;
};

struct game {
    int round;
    struct player players[MAX_PLAYERS];
};

void *thread_player(void *arg) {
    struct game *game = arg;
    int id = game->players[game->round].id;
    char name[20];
    printf("Player %d, enter your name: ", id);
    scanf("%s", name);
    strcpy(game->players[game->round].name, name);
    printf("Player %d, press enter to roll the dice...\n", id);
    fflush(stdout);
    fflush(stdin);
    scanf("%d", &game->players[game->round].score);
    printf("Player %d rolled %d\n", id, game->players[game->round].score);
    pthread_exit(0);
}

void play_game(struct game *game) {
    int i;
    for (i = 0; i < MAX_ROUNDS; i++) {
        printf("Round %d:\n", i+1);
        int j;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (game->players[j].score == 0) {
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, thread_player, game);
                game->players[j].id = j;
                game->round++;
            }
        }
        printf("\n");
    }
}

int main() {
    struct game game;
    game.round = 0;
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        strcpy(game.players[i].name, "");
        game.players[i].score = 0;
        game.players[i].id = -1;
    }
    play_game(&game);
    return 0;
}