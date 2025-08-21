//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_PLAYERS 5
#define NUM_DECKS 2

typedef struct {
    int rank;
    int suit;
} card;

typedef struct {
    card hand[NUM_CARDS];
    int score;
} player;

void print_card(card c) {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"clubs", "diamonds", "hearts", "spades"};
    printf("%s of %s\n", ranks[c.rank], suits[c.suit]);
}

void print_hand(player p) {
    for (int i = 0; i < NUM_CARDS; i++) {
        print_card(p.hand[i]);
    }
}

int compare_cards(card c1, card c2) {
    if (c1.rank > c2.rank) {
        return 1;
    } else if (c1.rank < c2.rank) {
        return -1;
    } else {
        return 0;
    }
}

int compare_hands(player p1, player p2) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int result = compare_cards(p1.hand[i], p2.hand[i]);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    // Create the deck
    card deck[NUM_DECKS * 52];
    int deck_index = 0;
    for (int i = 0; i < NUM_DECKS; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 13; k++) {
                deck[deck_index].rank = k;
                deck[deck_index].suit = j;
                deck_index++;
            }
        }
    }

    // Shuffle the deck
    for (int i = 0; i < NUM_DECKS * 52; i++) {
        int j = rand() % (NUM_DECKS * 52);
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Deal the cards
    player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            players[i].hand[j] = deck[deck_index];
            deck_index++;
        }
    }

    // Print the players' hands
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand:\n", i + 1);
        print_hand(players[i]);
        printf("\n");
    }

    // Determine the winner
    int winner = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int score = 0;
        for (int j = 0; j < NUM_CARDS; j++) {
            score += players[i].hand[j].rank;
        }
        players[i].score = score;
        if (score > players[winner].score) {
            winner = i;
        }
    }

    // Print the winner
    printf("The winner is Player %d!\n", winner + 1);

    return 0;
}