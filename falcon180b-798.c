//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10
#define MAX_NUMBERS 75

typedef struct {
    int numbers[MAX_NUMBERS];
    int num_called;
} Card;

typedef struct {
    char name[20];
    int num_cards;
    Card cards[MAX_CARDS];
} Player;

void init_card(Card *card) {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        card->numbers[i] = -1;
    }
    card->numbers[0] = 0;
    card->numbers[1] = 1;
    card->numbers[2] = 2;
    card->numbers[3] = 3;
    card->numbers[4] = 4;
    card->numbers[5] = 5;
    card->numbers[6] = 6;
    card->numbers[7] = 7;
    card->numbers[8] = 8;
    card->numbers[9] = 9;
    card->num_called = 0;
}

void init_player(Player *player) {
    strcpy(player->name, "Player");
    player->num_cards = 0;
    for (int i = 0; i < MAX_CARDS; i++) {
        init_card(&player->cards[i]);
    }
}

void init_game(Player *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        init_player(&players[i]);
    }
    srand(time(NULL));
}

void print_card(Card *card) {
    printf("Card:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        if (card->numbers[i] >= 0) {
            printf("%d ", card->numbers[i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");
}

void print_player(Player *player) {
    printf("Player: %s\n", player->name);
    for (int i = 0; i < player->num_cards; i++) {
        print_card(&player->cards[i]);
    }
}

void print_game(Player *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        printf("Player %d:\n", i + 1);
        print_player(&players[i]);
    }
}

int main() {
    Player players[MAX_PLAYERS];
    int num_players = 2;
    init_game(players, num_players);
    print_game(players, num_players);

    return 0;
}