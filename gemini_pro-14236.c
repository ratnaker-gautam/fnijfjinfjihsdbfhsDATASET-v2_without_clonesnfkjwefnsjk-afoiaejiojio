//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <limits.h>

#define CARDS 52
#define PLAYERS 4

typedef struct {
    int cards[CARDS];
    int count;
} deck_t;

typedef struct {
    int hand[CARDS];
    int count;
} hand_t;

typedef struct {
    int score;
    int wins;
} player_t;

void shuffle(deck_t *deck) {
    int i, j, tmp;

    for (i = 0; i < CARDS; i++) {
        deck->cards[i] = i;
    }

    for (i = 0; i < CARDS; i++) {
        j = rand() % CARDS;
        tmp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = tmp;
    }
}

void deal(deck_t *deck, hand_t *hands) {
    int i, j;

    for (i = 0; i < CARDS; i++) {
        for (j = 0; j < PLAYERS; j++) {
            hands[j].hand[hands[j].count++] = deck->cards[i];
        }
    }
}

void print_hand(hand_t *hand) {
    int i;

    for (i = 0; i < hand->count; i++) {
        printf("%d ", hand->hand[i]);
    }

    printf("\n");
}

int compare_hands(hand_t *hand1, hand_t *hand2) {
    int i;

    for (i = 0; i < hand1->count; i++) {
        if (hand1->hand[i] != hand2->hand[i]) {
            return 0;
        }
    }

    return 1;
}

void update_scores(player_t *players, hand_t *hands) {
    int i, j;

    for (i = 0; i < PLAYERS; i++) {
        for (j = 0; j < PLAYERS; j++) {
            if (i == j) {
                continue;
            }

            if (compare_hands(&hands[i], &hands[j])) {
                players[i].score++;
                players[i].wins++;
            }
        }
    }
}

void print_scores(player_t *players) {
    int i;

    for (i = 0; i < PLAYERS; i++) {
        printf("Player %d: score %d, wins %d\n", i + 1, players[i].score, players[i].wins);
    }
}

int main() {
    deck_t deck;
    hand_t hands[PLAYERS];
    player_t players[PLAYERS];
    int i;

    srand(time(NULL));

    shuffle(&deck);
    deal(&deck, hands);

    for (i = 0; i < PLAYERS; i++) {
        print_hand(&hands[i]);
    }

    update_scores(players, hands);
    print_scores(players);

    return 0;
}