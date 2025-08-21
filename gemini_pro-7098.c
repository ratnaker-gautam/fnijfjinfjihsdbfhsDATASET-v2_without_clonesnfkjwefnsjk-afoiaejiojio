//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card suits and ranks
enum suit { CLUBS, DIAMONDS, HEARTS, SPADES };
enum rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

// Card structure
typedef struct card {
    enum suit suit;
    enum rank rank;
} card;

// Deck of cards
typedef struct deck {
    card cards[52];
    int top_card;
} deck;

// Player structure
typedef struct player {
    card hand[5];
    int hand_size;
} player;

// Function to initialize a deck of cards
void initialize_deck(deck *d) {
    int i, j, k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 13; j++) {
            d->cards[k].suit = i;
            d->cards[k].rank = j;
            k++;
        }
    }
}

// Function to shuffle a deck of cards
void shuffle_deck(deck *d) {
    int i, j, k;
    card temp;
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        k = rand() % 52;
        temp = d->cards[j];
        d->cards[j] = d->cards[k];
        d->cards[k] = temp;
    }
}

// Function to deal a card to a player
void deal_card(deck *d, player *p) {
    p->hand[p->hand_size++] = d->cards[d->top_card++];
}

// Function to compare two cards
int compare_cards(card *c1, card *c2) {
    if (c1->rank > c2->rank) {
        return 1;
    } else if (c1->rank < c2->rank) {
        return -1;
    } else {
        return 0;
    }
}

// Function to compare two hands
int compare_hands(player *p1, player *p2) {
    int i;
    for (i = 0; i < 5; i++) {
        int result = compare_cards(&p1->hand[i], &p2->hand[i]);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// Function to print a card
void print_card(card *c) {
    char *suit_names[] = { "Clubs", "Diamonds", "Hearts", "Spades" };
    char *rank_names[] = { "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace" };
    printf("%s of %s", rank_names[c->rank], suit_names[c->suit]);
}

// Function to print a hand
void print_hand(player *p) {
    int i;
    for (i = 0; i < p->hand_size; i++) {
        print_card(&p->hand[i]);
        printf(" ");
    }
    printf("\n");
}

// Function to play a round of poker
void play_round(deck *d, player *p1, player *p2) {
    // Deal the cards
    deal_card(d, p1);
    deal_card(d, p2);
    deal_card(d, p1);
    deal_card(d, p2);
    deal_card(d, p1);
    deal_card(d, p2);

    // Print the hands
    printf("Player 1's hand: ");
    print_hand(p1);
    printf("Player 2's hand: ");
    print_hand(p2);

    // Compare the hands
    int result = compare_hands(p1, p2);

    // Print the result
    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

// Main function
int main() {
    // Initialize the deck of cards
    deck d;
    initialize_deck(&d);

    // Shuffle the deck of cards
    shuffle_deck(&d);

    // Create two players
    player p1, p2;

    // Play a round of poker
    play_round(&d, &p1, &p2);

    return 0;
}