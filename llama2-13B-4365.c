//LLAMA2-13B DATASET v1.0 Category: Poker Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Structure to hold a hand of cards
typedef struct {
    int suit;  // suit (heart, diamond, club, or spade)
    int rank;  // rank (Ace-10)
} card_t;

// Structure to hold the deck of cards
typedef struct {
    card_t cards[DECK_SIZE];  // array of cards
    int top;  // top card index
} deck_t;

// Function to shuffle the deck
void shuffle(deck_t *deck) {
    int i, j, temp;
    for (i = 0; i < DECK_SIZE; i++) {
        for (j = i + 1; j < DECK_SIZE; j++) {
            temp = deck->cards[i].rank;
            deck->cards[i].rank = deck->cards[j].rank;
            deck->cards[j].rank = temp;
            temp = deck->cards[i].suit;
            deck->cards[i].suit = deck->cards[j].suit;
            deck->cards[j].suit = temp;
        }
    }
}

// Function to deal cards to players
void deal(deck_t *deck, int num_players) {
    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < HAND_SIZE; j++) {
            deck->cards[i * HAND_SIZE + j].suit = rand() % 4;  // select a suit randomly
            deck->cards[i * HAND_SIZE + j].rank = rand() % 13;  // select a rank randomly
        }
    }
}

// Function to evaluate the hand strength
int evaluate(card_t hand[HAND_SIZE]) {
    int score = 0;
    int flush = 0;
    int straight = 0;
    int three_of_kind = 0;
    int two_pair = 0;
    int one_pair = 0;
    int high_card = 0;

    // check for flush
    for (int i = 0; i < HAND_SIZE; i++) {
        if (hand[i].suit == hand[i + 1].suit && hand[i].suit == hand[i + 2].suit) {
            flush = 1;
            break;
        }
    }

    // check for straight
    for (int i = 0; i < HAND_SIZE - 1; i++) {
        if (hand[i].rank + 1 == hand[i + 1].rank) {
            straight = 1;
            break;
        }
    }

    // check for three_of_kind
    for (int i = 0; i < HAND_SIZE; i++) {
        if (hand[i].rank == hand[i + 1].rank && hand[i].rank == hand[i + 2].rank) {
            three_of_kind = 1;
            break;
        }
    }

    // check for two_pair
    for (int i = 0; i < HAND_SIZE; i++) {
        if (hand[i].rank == hand[i + 1].rank && hand[i].rank != hand[i + 2].rank) {
            two_pair = 1;
            break;
        }
    }

    // check for one_pair
    for (int i = 0; i < HAND_SIZE; i++) {
        if (hand[i].rank == hand[i + 1].rank) {
            one_pair = 1;
            break;
        }
    }

    // check for high_card
    if (flush == 0 && straight == 0 && three_of_kind == 0 && two_pair == 0 && one_pair == 0) {
        high_card = hand[0].rank;
    }

    // evaluate the hand
    score = (flush + straight + three_of_kind + two_pair + one_pair) * 10 + high_card;

    return score;
}

int main() {
    srand(time(NULL));  // seed the random number generator

    // create the deck
    deck_t deck;
    for (int i = 0; i < DECK_SIZE; i++) {
        deck.cards[i].suit = rand() % 4;  // select a suit randomly
        deck.cards[i].rank = rand() % 13;  // select a rank randomly
    }

    // shuffle the deck
    shuffle(&deck);

    // deal the cards to the players
    int num_players = 5;
    card_t player_hands[num_players][HAND_SIZE];
    for (int i = 0; i < num_players; i++) {
        deal(&deck, HAND_SIZE);
        for (int j = 0; j < HAND_SIZE; j++) {
            player_hands[i][j] = deck.cards[i * HAND_SIZE + j];
        }
    }

    // evaluate the hands
    int scores[num_players];
    for (int i = 0; i < num_players; i++) {
        scores[i] = evaluate(player_hands[i]);
    }

    // print the scores
    for (int i = 0; i < num_players; i++) {
        printf("%d. %s\n", i + 1, scores[i] < 10 ? "Lose" : "Win");
    }

    return 0;
}