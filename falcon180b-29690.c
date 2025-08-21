//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

typedef struct {
    int value;
    char *name;
} Card;

typedef struct {
    char name[50];
    int score;
} Player;

void init_cards(Card cards[MAX_CARDS]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        cards[i].value = i + 1;
        sprintf(cards[i].name, "Card %d", cards[i].value);
    }
}

void shuffle_cards(Card cards[MAX_CARDS]) {
    int i, j, temp;
    srand(time(NULL));
    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        temp = cards[i].value;
        cards[i].value = cards[j].value;
        cards[j].value = temp;
    }
}

void print_card(Card card) {
    printf("%s (%d)\n", card.name, card.value);
}

void init_players(Player players[MAX_PLAYERS]) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
    }
}

void draw_card(Card deck[MAX_CARDS], int *card_index, Player *player) {
    Card card = deck[*card_index];
    player->score += card.value;
    printf("%s drew %s and now has a score of %d.\n", player->name, card.name, player->score);
    (*card_index)++;
}

int main() {
    Card cards[MAX_CARDS];
    init_cards(cards);
    shuffle_cards(cards);

    Player players[MAX_PLAYERS];
    init_players(players);

    int num_players = 5;
    int card_index = 0;

    printf("Welcome to Bingo Simulator!\n");
    while (card_index < MAX_CARDS) {
        int player_index = rand() % num_players;
        draw_card(cards, &card_index, &players[player_index]);
    }

    return 0;
}