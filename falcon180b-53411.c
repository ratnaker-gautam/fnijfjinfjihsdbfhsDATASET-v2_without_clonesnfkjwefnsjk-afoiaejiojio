//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 100
#define NUM_BINGO 5

typedef struct {
    char name[20];
    int score;
} player_t;

typedef struct {
    int id;
    char name[20];
} card_t;

void init_card(card_t *card) {
    card->id = rand() % MAX_CARDS;
    sprintf(card->name, "Card %d", card->id);
}

void init_player(player_t *player) {
    sprintf(player->name, "Player %d", rand() % MAX_PLAYERS);
    player->score = 0;
}

void print_card(card_t *card) {
    printf("Card %s:\n", card->name);
    for (int i = 0; i < NUM_BINGO; i++) {
        printf("%d ", card->id % 15 + 1);
    }
    printf("\n");
}

void play_bingo(player_t *player, card_t *card) {
    int num_called = 0;
    int bingo = 0;
    int called_nums[NUM_BINGO];
    for (int i = 0; i < NUM_BINGO; i++) {
        called_nums[i] = rand() % 15 + 1;
        printf("Called number %d\n", called_nums[i]);
        if (card->id % 15 + 1 == called_nums[i]) {
            printf("Player %s got a BINGO!\n", player->name);
            bingo = 1;
            break;
        }
    }
    if (bingo) {
        player->score++;
    } else {
        printf("No BINGO for player %s\n", player->name);
    }
}

int main() {
    srand(time(NULL));

    player_t players[MAX_PLAYERS];
    card_t cards[MAX_CARDS];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        init_player(&players[i]);
    }

    for (int i = 0; i < MAX_CARDS; i++) {
        init_card(&cards[i]);
    }

    int num_rounds = 5;
    for (int i = 0; i < num_rounds; i++) {
        for (int j = 0; j < MAX_PLAYERS; j++) {
            play_bingo(&players[j], &cards[j]);
        }
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %s final score: %d\n", players[i].name, players[i].score);
    }

    return 0;
}