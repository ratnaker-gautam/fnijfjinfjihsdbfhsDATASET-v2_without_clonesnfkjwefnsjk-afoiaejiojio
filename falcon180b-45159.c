//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 10

// player structure
typedef struct {
    char name[20];
    int score;
} player_t;

// function prototypes
void init_players(player_t players[]);
void print_players(player_t players[]);
int get_player_index(player_t players[], int num_players, char* name);
void play_round(player_t players[], int num_players);
int get_winner(player_t players[], int num_players);

int main() {
    srand(time(NULL));

    // initialize players
    player_t players[MAX_PLAYERS];
    init_players(players);

    // play multiple rounds
    int num_rounds = rand() % MAX_ROUNDS + 1;
    for (int i = 0; i < num_rounds; i++) {
        play_round(players, MAX_PLAYERS);
        printf("Round %d winner: %s\n", i+1, players[get_winner(players, MAX_PLAYERS)].name);
    }

    return 0;
}

void init_players(player_t players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        sprintf(players[i].name, "Player %d", i+1);
    }
}

void print_players(player_t players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int get_player_index(player_t players[], int num_players, char* name) {
    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void play_round(player_t players[], int num_players) {
    int round_winner = rand() % num_players;
    players[round_winner].score++;
}

int get_winner(player_t players[], int num_players) {
    int max_score = 0;
    int winner_index = -1;
    for (int i = 0; i < num_players; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner_index = i;
        }
    }
    return winner_index;
}