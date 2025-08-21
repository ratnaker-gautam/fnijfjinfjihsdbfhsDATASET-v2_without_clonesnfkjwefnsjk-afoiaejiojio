//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define NUM_CARDS 52

typedef struct player {
    char name[50];
    int score;
} Player;

Player players[NUM_PLAYERS];

void initialize_players() {
    srand(time(NULL));

    for (int i = 0; i < NUM_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = rand() % 1000;
    }
}

int main() {
    int num_rounds = 10;

    printf("Welcome to C Poker Game!\n");
    printf("Number of players: %d\n", NUM_PLAYERS);
    printf("Number of cards: %d\n", NUM_CARDS);

    initialize_players();

    for (int i = 0; i < num_rounds; i++) {
        printf("Round %d:\n", i + 1);
        printf("=====================\n");

        for (int j = 0; j < NUM_PLAYERS; j++) {
            printf("Player %s: %d\n", players[j].name, players[j].score);
        }

        for (int k = 0; k < NUM_PLAYERS; k++) {
            for (int l = 0; l < NUM_PLAYERS; l++) {
                if (k == l) continue;

                int hand = draw_card(k);
                int opponent = draw_card(l);

                if (hand > opponent) {
                    printf("Player %s wins against Player %s!\n", players[k].name, players[l].name);
                    players[k].score += 100;
                } else if (opponent > hand) {
                    printf("Player %s wins against Player %s!\n", players[l].name, players[k].name);
                    players[l].score += 100;
                } else {
                    printf("It's a tie!\n");
                }
            }
        }

        printf("\n");
    }

    for (int j = 0; j < NUM_PLAYERS; j++) {
        printf("Final scores:\n");
        printf("=================\n");
        printf("%s: %d\n", players[j].name, players[j].score);
    }

    return 0;
}

int draw_card(int player_index) {
    return rand() % NUM_CARDS + 1;
}