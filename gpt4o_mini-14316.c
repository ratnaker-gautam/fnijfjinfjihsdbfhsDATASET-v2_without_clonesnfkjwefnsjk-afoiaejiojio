//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARDS_PER_SUIT 13
#define NUMBER_OF_SUITS 4
#define TOTAL_CARDS (CARDS_PER_SUIT * NUMBER_OF_SUITS)
#define PLAYERS 2

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef struct {
    Suit suit;
    int rank;
} Card;

typedef struct {
    Card hand[5];
} Player;

Card deck[TOTAL_CARDS];
Player players[PLAYERS];

// Function prototypes
void initialize_deck();
void shuffle_deck();
void deal_cards();
void print_cards(Player player);
int evaluate_hand(Player player);
void play_game();

int main() {
    srand(time(NULL)); // Seed for randomness
    play_game();
    return 0;
}

// Function to initialize the deck of cards
void initialize_deck() {
    int index = 0;
    for (int suit = HEARTS; suit <= SPADES; suit++) {
        for (int rank = 0; rank < CARDS_PER_SUIT; rank++) {
            deck[index].suit = suit;
            deck[index].rank = rank + 1; // Ranks from 1 to 13
            index++;
        }
    }
}

// Function to shuffle the deck using Fisher-Yates algorithm
void shuffle_deck() {
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal cards to players
void deal_cards() {
    for (int i = 0; i < PLAYERS; i++) {
        for (int j = 0; j < 5; j++) {
            players[i].hand[j] = deck[i * 5 + j];
        }
    }
}

// Function to print the cards held by a player
void print_cards(Player player) {
    for (int i = 0; i < 5; i++) {
        printf("Card %d: ", i + 1);
        switch (player.hand[i].suit) {
            case HEARTS: printf("Hearts "); break;
            case DIAMONDS: printf("Diamonds "); break;
            case CLUBS: printf("Clubs "); break;
            case SPADES: printf("Spades "); break;
        }
        printf("Rank: %d\n", player.hand[i].rank);
    }
}

// Function to evaluate the player's hand (simple version)
int evaluate_hand(Player player) {
    int total_score = 0;
    for (int i = 0; i < 5; i++) {
        total_score += player.hand[i].rank; // Simple score based on rank sum
    }
    return total_score; // Higher score wins
}

// Main game loop
void play_game() {
    initialize_deck();
    shuffle_deck();
    deal_cards();

    for (int i = 0; i < PLAYERS; i++) {
        printf("Player %d's Cards:\n", i + 1);
        print_cards(players[i]);
    }

    int player_scores[PLAYERS];
    for (int i = 0; i < PLAYERS; i++) {
        player_scores[i] = evaluate_hand(players[i]);
    }

    if (player_scores[0] > player_scores[1]) {
        printf("Player 1 wins with score of %d!\n", player_scores[0]);
    } else if (player_scores[0] < player_scores[1]) {
        printf("Player 2 wins with score of %d!\n", player_scores[1]);
    } else {
        printf("It's a tie with both scoring %d!\n", player_scores[0]);
    }
}