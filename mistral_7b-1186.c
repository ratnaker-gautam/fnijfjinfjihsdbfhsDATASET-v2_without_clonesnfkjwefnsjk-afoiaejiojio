//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 3
#define NUM_CARDS 5

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    char name[20];
    int hand[NUM_CARDS];
    int score;
} Player;

void deal_hand(Player *player);
void print_hand(Player *player);
void print_scores(Player players[NUM_PLAYERS]);
void determine_winner(Player players[NUM_PLAYERS]);

int main() {
    srand(time(NULL));

    Player players[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        deal_hand(&players[i]);
    }

    printf("---- POKER GAME ----\n");

    determine_winner(players);

    return 0;
}

void deal_hand(Player *player) {
    for (int i = 0; i < NUM_CARDS; i++) {
        Card card;
        card.value = rand() % 13 + 1;
        card.suit = rand() % 4 + 'A';
        player->hand[i] = card.value;
    }
}

void print_hand(Player *player) {
    printf("%s: ", player->name);
    for (int i = 0; i < NUM_CARDS; i++) {
        if (i > 0) printf(" ");
        printf("Card %d: Value %d, Suit %c", i + 1, player->hand[i], player->hand[i] > 9 && player->hand[i] < 14 ? player->hand[i] % 10 + '0' : player->hand[i] > 12 && player->hand[i] < 14 ? player->hand[i] - 10 + 'A' : player->hand[i] > 10 && player->hand[i] < 14 ? player->hand[i] - 13 + 'A' : player->hand[i]);
    }
    printf("\n");
}

void print_scores(Player players[NUM_PLAYERS]) {
    printf("\nScores:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int sum = 0;
        for (int j = 0; j < NUM_CARDS; j++) {
            sum += players[i].hand[j];
        }
        players[i].score = sum;
        printf("%s: %d\n", players[i].name, sum);
    }
}

void determine_winner(Player players[NUM_PLAYERS]) {
    print_scores(players);

    int highest_score = players[0].score;
    int winning_index = 0;

    for (int i = 1; i < NUM_PLAYERS; i++) {
        if (players[i].score > highest_score) {
            highest_score = players[i].score;
            winning_index = i;
        }
    }

    printf("\nThe winner is %s with a score of %d.\n", players[winning_index].name, highest_score);
}