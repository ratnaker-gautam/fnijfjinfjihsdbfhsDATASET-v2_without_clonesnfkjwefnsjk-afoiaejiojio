//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_IN_HAND 5

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initialize_deck() {
    int k = 0;
    char suits[] = {'H', 'D', 'C', 'S'};
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[k].suit = suits[i];
            deck[k].rank = ranks[j];
            k++;
        }
    }
}

void shuffle_deck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void print_card(Card c) {
    printf("%c%c ", c.rank, c.suit);
}

void print_hand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        print_card(player.hand[i]);
    }
    printf("\n");
}

int evaluate_hand(Player player) {
    // Simple evaluation logic based on high card (1-13 for 2-A)
    int rank_count[15] = {0}; // 1 to 13 + 0 index unused
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        char rank = player.hand[i].rank;
        if (rank >= '2' && rank <= '9') {
            rank_count[rank - '0']++;
        } else if (rank == 'T') {
            rank_count[10]++;
        } else if (rank == 'J') {
            rank_count[11]++;
        } else if (rank == 'Q') {
            rank_count[12]++;
        } else if (rank == 'K') {
            rank_count[13]++;
        } else {
            rank_count[14]++; // Ace
        }
    }

    // Find highest card
    for (int i = 14; i >= 1; i--) {
        if (rank_count[i] > 0) {
            return i; // Returns the highest card's rank value
        }
    }
    return 0; // Should never reach here in a valid hand
}

void determine_winner() {
    int best_hand_index = 0;
    int best_hand_value = evaluate_hand(players[0]);
    
    for (int i = 1; i < NUM_PLAYERS; i++) {
        int current_hand_value = evaluate_hand(players[i]);
        if (current_hand_value > best_hand_value) {
            best_hand_value = current_hand_value;
            best_hand_index = i;
        }
    }
    
    printf("Player %d wins with hand: ", best_hand_index + 1);
    print_hand(players[best_hand_index]);
}

int main() {
    srand(time(NULL));
    initialize_deck();
    shuffle_deck();
    deal_cards();
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        print_hand(players[i]);
    }
    
    determine_winner();
    
    return 0;
}