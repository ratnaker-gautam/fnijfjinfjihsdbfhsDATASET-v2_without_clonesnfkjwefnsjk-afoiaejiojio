//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define CARDS_IN_HAND 2
#define CARDS_ON_TABLE 5
#define NUM_PLAYERS 2

typedef struct {
    int value; // 1-13 for Ace to King, suit is ignored
    int suit;  // 0-3 for Hearts, Diamonds, Clubs, Spades
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int rank; // To hold the rank of the player's hand for comparison
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initialize_deck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].value = (i % 13) + 1; // 1 through 13
        deck[i].suit = i / 13;         // 0, 1, 2, 3 for each suit
    }
}

void shuffle_deck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int rand_index = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[rand_index];
        deck[rand_index] = temp;
    }
}

void deal_hands() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void deal_table_cards(Card table[CARDS_ON_TABLE]) {
    for (int i = 0; i < CARDS_ON_TABLE; i++) {
        table[i] = deck[NUM_PLAYERS * CARDS_IN_HAND + i];
    }
}

void print_card(Card card) {
    const char *values[] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    printf("%s of %s\n", values[card.value - 1], suits[card.suit]);
}

void print_player_hand(int player_index) {
    printf("Player %d's hand:\n", player_index + 1);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        print_card(players[player_index].hand[i]);
    }
}

void print_table_cards(Card table[CARDS_ON_TABLE]) {
    printf("Table Cards:\n");
    for (int i = 0; i < CARDS_ON_TABLE; i++) {
        print_card(table[i]);
    }
}

int evaluate_hand(Player player, Card table[CARDS_ON_TABLE]) {
    // Dummy evaluation: summing the values of the hand
    int total_value = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        total_value += player.hand[i].value;
    }
    for (int j = 0; j < CARDS_ON_TABLE; j++) {
        total_value += table[j].value;
    }
    return total_value; // Return total value as a simple score
}

void determine_winner() {
    int max_score = 0;
    int winner_index = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].rank = evaluate_hand(players[i], deck + (NUM_PLAYERS * CARDS_IN_HAND));
        if (players[i].rank > max_score) {
            max_score = players[i].rank;
            winner_index = i;
        }
    }

    printf("Player %d wins with a score of %d!\n", winner_index + 1, max_score);
}

int main() {
    srand(time(NULL));
    Card table[CARDS_ON_TABLE];

    initialize_deck();
    shuffle_deck();
    deal_hands();
    deal_table_cards(table);
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        print_player_hand(i);
    }

    print_table_cards(table);
    determine_winner();

    return 0;
}