//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define NUM_HAND_CARDS 5

typedef struct {
    char rank;
    char suit;
} Card;

typedef struct {
    Card hand[NUM_HAND_CARDS];
    int num_cards;
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initialize_deck() {
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    char suits[] = {'H', 'D', 'C', 'S'};
    int index = 0;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            deck[index].rank = ranks[j];
            deck[index].suit = suits[i];
            index++;
        }
    }
}

void shuffle_deck() {
    srand(time(NULL));
    for(int i = 0; i < NUM_CARDS; i++) {
        int rand_index = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[rand_index];
        deck[rand_index] = temp;
    }
}

void deal_cards() {
    for(int i = 0; i < NUM_PLAYERS; i++) {
        players[i].num_cards = NUM_HAND_CARDS;
        for(int j = 0; j < NUM_HAND_CARDS; j++) {
            players[i].hand[j] = deck[i * NUM_HAND_CARDS + j];
        }
    }
}

void display_hand(Player player, int player_number) {
    printf("Player %d's hand: ", player_number + 1);
    for(int i = 0; i < player.num_cards; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void display_deck() {
    printf("Deck:\n");
    for(int i = 0; i < NUM_CARDS; i++) {
        printf("%c%c ", deck[i].rank, deck[i].suit);
        if ((i + 1) % 13 == 0) printf("\n");
    }
}

int main() {
    printf("Welcome to the C Poker Game!\n");

    // Initialize and shuffle the deck
    initialize_deck();
    shuffle_deck();

    // Deal cards to players
    deal_cards();

    // Display hands of players
    for(int i = 0; i < NUM_PLAYERS; i++) {
        display_hand(players[i], i);
    }

    // Optional: Display the deck for debugging
    // display_deck();

    // Game logic for Poker can be implemented here...

    printf("Thanks for playing!\n");
    return 0;
}