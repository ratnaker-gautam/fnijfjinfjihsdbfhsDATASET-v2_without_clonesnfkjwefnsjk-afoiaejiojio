//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100

typedef struct {
    int id;
    char name[20];
} Player;

typedef struct {
    int value;
    char name[20];
} Card;

void init_cards(Card cards[]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        cards[i].value = i + 1;
        sprintf(cards[i].name, "Card %d", cards[i].value);
    }
}

void shuffle_cards(Card cards[]) {
    int i, j, temp;
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = i + 1; j < MAX_CARDS; j++) {
            if (rand() % 2 == 0) {
                temp = cards[i].value;
                cards[i].value = cards[j].value;
                cards[j].value = temp;
            }
        }
    }
}

void print_card(Card card) {
    printf("%s (%d)\n", card.name, card.value);
}

void init_player(Player *player) {
    printf("Enter your name: ");
    scanf("%s", player->name);
    player->id = rand() % MAX_PLAYERS;
}

int main() {
    srand(time(NULL));

    Card cards[MAX_CARDS];
    init_cards(cards);
    shuffle_cards(cards);

    Player players[MAX_PLAYERS];
    int num_players;

    printf("How many players? ");
    scanf("%d", &num_players);

    int i;
    for (i = 0; i < num_players; i++) {
        init_player(&players[i]);
    }

    int current_player = 0;
    int cards_left = MAX_CARDS;

    while (cards_left > 0) {
        print_card(cards[--cards_left]);
        if (current_player == num_players - 1) {
            current_player = 0;
        } else {
            current_player++;
        }
    }

    return 0;
}