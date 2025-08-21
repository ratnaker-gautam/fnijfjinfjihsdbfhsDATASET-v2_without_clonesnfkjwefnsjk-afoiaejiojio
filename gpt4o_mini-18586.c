//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef struct Card {
    int rank; // 0-12 (0 = Two, 12 = Ace)
    int suit; // 0-3 (0 = Hearts, 1 = Diamonds, 2 = Clubs, 3 = Spades)
} Card;

typedef struct Hand {
    Card cards[NUM_CARDS];
} Hand;

const char *rank_names[] = {
    "Two", "Three", "Four", "Five", "Six", 
    "Seven", "Eight", "Nine", "Ten", 
    "Jack", "Queen", "King", "Ace"
};

const char *suit_names[] = {
    "Hearts", "Diamonds", "Clubs", "Spades"
};

// Function prototypes
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Hand *hand);
void printHand(const Hand *hand);
int evaluateHand(const Hand *hand);
void compareHands(int player_score, int opponent_score);

int main() {
    srand(time(0)); // Seed for random number generation

    Card deck[NUM_RANKS * NUM_SUITS];
    for (int i = 0; i < NUM_RANKS; i++) {
        for (int j = 0; j < NUM_SUITS; j++) {
            deck[i * NUM_SUITS + j].rank = i;
            deck[i * NUM_SUITS + j].suit = j;
        }
    }

    shuffleDeck(deck);

    Hand player_hand, opponent_hand;
    dealCards(deck, &player_hand);
    dealCards(deck, &opponent_hand);

    printf("Your hand:\n");
    printHand(&player_hand);

    printf("\nOpponent's hand:\n");
    printHand(&opponent_hand);

    int player_score = evaluateHand(&player_hand);
    int opponent_score = evaluateHand(&opponent_hand);

    compareHands(player_score, opponent_score);

    return 0;
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_RANKS * NUM_SUITS; i++) {
        int j = rand() % (NUM_RANKS * NUM_SUITS);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[], Hand *hand) {
    for (int i = 0; i < NUM_CARDS; i++) {
        hand->cards[i] = deck[i];
    }
}

void printHand(const Hand *hand) {
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", rank_names[hand->cards[i].rank], suit_names[hand->cards[i].suit]);
    }
}

int evaluateHand(const Hand *hand) {
    // Simple evaluation: highest card value
    int highest_card = 0;
    for (int i = 0; i < NUM_CARDS; i++) {
        if (hand->cards[i].rank > highest_card) {
            highest_card = hand->cards[i].rank;
        }
    }
    return highest_card;
}

void compareHands(int player_score, int opponent_score) {
    if (player_score > opponent_score) {
        printf("\nYou win with a high card: %s!\n", rank_names[player_score]);
    } else if (player_score < opponent_score) {
        printf("\nOpponent wins with a high card: %s!\n", rank_names[opponent_score]);
    } else {
        printf("\nIt's a tie!\n");
    }
}