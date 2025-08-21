//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 2
#define NUM_CARDS 5

typedef struct card {
    int suit;
    int value;
} card;

typedef struct player {
    card cards[NUM_CARDS];
    int score;
} player;

void shuffle_deck(card deck[]) {
    srand(time(NULL));

    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;

        card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(card deck[], player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            players[i].cards[j] = deck[i * NUM_CARDS + j];
        }
    }
}

int compare_cards(card a, card b) {
    if (a.value > b.value) {
        return 1;
    } else if (a.value < b.value) {
        return -1;
    } else {
        return 0;
    }
}

int evaluate_hand(player player) {
    int score = 0;

    // Check for a pair
    for (int i = 0; i < NUM_CARDS - 1; i++) {
        for (int j = i + 1; j < NUM_CARDS; j++) {
            if (player.cards[i].value == player.cards[j].value) {
                score += 1;
            }
        }
    }

    // Check for a two pair
    if (score == 2) {
        score += 1;
    }

    // Check for a three of a kind
    for (int i = 0; i < NUM_CARDS - 2; i++) {
        for (int j = i + 1; j < NUM_CARDS - 1; j++) {
            for (int k = j + 1; k < NUM_CARDS; k++) {
                if (player.cards[i].value == player.cards[j].value &&
                    player.cards[i].value == player.cards[k].value) {
                    score += 3;
                }
            }
        }
    }

    // Check for a straight
    for (int i = 0; i < NUM_CARDS - 1; i++) {
        if (player.cards[i].value + 1 != player.cards[i + 1].value) {
            break;
        }

        if (i == NUM_CARDS - 2) {
            score += 4;
        }
    }

    // Check for a flush
    for (int i = 0; i < NUM_CARDS - 1; i++) {
        if (player.cards[i].suit != player.cards[i + 1].suit) {
            break;
        }

        if (i == NUM_CARDS - 2) {
            score += 5;
        }
    }

    // Check for a full house
    if (score == 3 && (player.cards[0].value == player.cards[1].value ||
                        player.cards[1].value == player.cards[2].value ||
                        player.cards[2].value == player.cards[3].value ||
                        player.cards[3].value == player.cards[4].value)) {
        score += 6;
    }

    // Check for a four of a kind
    for (int i = 0; i < NUM_CARDS - 3; i++) {
        for (int j = i + 1; j < NUM_CARDS - 2; j++) {
            for (int k = j + 1; k < NUM_CARDS - 1; j++) {
                for (int l = k + 1; l < NUM_CARDS; l++) {
                    if (player.cards[i].value == player.cards[j].value &&
                        player.cards[i].value == player.cards[k].value &&
                        player.cards[i].value == player.cards[l].value) {
                        score += 7;
                    }
                }
            }
        }
    }

    // Check for a straight flush
    if (score == 4 && (player.cards[0].suit == player.cards[1].suit &&
                       player.cards[1].suit == player.cards[2].suit &&
                       player.cards[2].suit == player.cards[3].suit &&
                       player.cards[3].suit == player.cards[4].suit)) {
        score += 8;
    }

    // Check for a royal flush
    if (score == 8 && (player.cards[0].value == 10 &&
                        player.cards[1].value == 11 &&
                        player.cards[2].value == 12 &&
                        player.cards[3].value == 13 &&
                        player.cards[4].value == 14)) {
        score += 9;
    }

    player.score = score;

    return score;
}

int main() {
    // Create the deck
    card deck[52];

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = i;
            deck[i * 13 + j].value = j + 1;
        }
    }

    // Shuffle the deck
    shuffle_deck(deck);

    // Create the players
    player players[NUM_PLAYERS];

    // Deal the cards
    deal_cards(deck, players);

    // Evaluate the hands
    for (int i = 0; i < NUM_PLAYERS; i++) {
        evaluate_hand(players[i]);
    }

    // Determine the winner
    int winning_player = -1;
    int winning_score = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > winning_score) {
            winning_player = i;
            winning_score = players[i].score;
        }
    }

    // Print the results
    printf("Player %d wins with a score of %d\n", winning_player + 1, winning_score);

    return 0;
}