//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 10

typedef struct {
    int id;
    int score;
    int ram_usage;
} Player;

Player players[MAX_PLAYERS];
int num_players;
int current_round;

void init_player(Player* player, int id) {
    player->id = id;
    player->score = 0;
    player->ram_usage = 0;
}

void print_player(Player player) {
    printf("Player %d: Score %d, RAM usage %d\n", player.id, player.score, player.ram_usage);
}

void start_round() {
    current_round++;
    printf("Round %d starting...\n", current_round);
}

void end_round() {
    int i;
    int max_score = 0;
    int max_ram_usage = 0;

    for (i = 0; i < num_players; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
        }

        if (players[i].ram_usage > max_ram_usage) {
            max_ram_usage = players[i].ram_usage;
        }
    }

    printf("Round %d ended! Max score: %d, Max RAM usage: %d\n", current_round, max_score, max_ram_usage);

    if (current_round >= MAX_ROUNDS) {
        printf("Game over!\n");
        exit(0);
    }
}

void* thread_func(void* arg) {
    int id = *(int*) arg;
    Player* player = &players[id];

    srand(time(NULL) + id);

    while (1) {
        int score = rand() % 100;
        int ram_usage = rand() % 100;

        player->score += score;
        player->ram_usage += ram_usage;

        usleep(100000);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_PLAYERS];

    printf("Enter number of players (max %d): ", MAX_PLAYERS);
    scanf("%d", &num_players);

    for (i = 0; i < num_players; i++) {
        init_player(&players[i], i);
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    for (i = 0; i < num_players; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}