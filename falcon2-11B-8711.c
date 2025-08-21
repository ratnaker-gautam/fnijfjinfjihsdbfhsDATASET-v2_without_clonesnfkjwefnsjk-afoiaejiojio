//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5

// Define the possible cards
#define HEARTS 0
#define DIAMONDS 1
#define CLUBS 2
#define SPADES 3

// Define the suits
#define CLUBS_SUIT 'C'
#define DIAMONDS_SUIT 'D'
#define HEARTS_SUIT 'H'
#define SPADES_SUIT 'S'

// Define the ranks
#define ACE 0
#define TWO 1
#define THREE 2
#define FOUR 3
#define FIVE 4
#define SIX 5
#define SEVEN 6
#define EIGHT 7
#define NINE 8
#define TEN 9
#define JACK 10
#define QUEEN 11
#define KING 12
#define ACE_JOKER 13
#define JOKER 14

typedef struct card {
    int suit;
    int rank;
} card;

typedef struct hand {
    card *cards;
    int num_cards;
    int value;
} hand;

hand create_hand(int num_cards) {
    hand hand;
    hand.cards = (card *) malloc(num_cards * sizeof(card));
    hand.num_cards = num_cards;
    hand.value = 0;
    return hand;
}

void print_hand(hand hand) {
    int i;
    for (i = 0; i < hand.num_cards; i++) {
        printf("%c %d\n", hand.cards[i].suit, hand.cards[i].rank);
    }
}

int compare_cards(card a, card b) {
    if (a.suit == b.suit) {
        if (a.rank == b.rank) {
            return 0;
        } else if (a.rank < b.rank) {
            return -1;
        } else {
            return 1;
        }
    } else {
        if (a.suit > b.suit) {
            return 1;
        } else if (a.suit < b.suit) {
            return -1;
        } else {
            return 0;
        }
    }
}

void shuffle_deck(card *deck) {
    int i, j;
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(card *deck, hand *hand, int num_cards) {
    int i;
    for (i = 0; i < num_cards; i++) {
        hand->cards[i] = deck[i];
    }
}

int get_value(hand hand) {
    int value = 0;
    int i;
    for (i = 0; i < hand.num_cards; i++) {
        if (hand.cards[i].suit == HEARTS) {
            value += (hand.cards[i].rank == JOKER)? 15 : 10;
        } else if (hand.cards[i].suit == DIAMONDS) {
            value += (hand.cards[i].rank == JOKER)? 15 : 10;
        } else if (hand.cards[i].suit == SPADES) {
            value += (hand.cards[i].rank == JOKER)? 15 : 10;
        } else if (hand.cards[i].suit == CLUBS) {
            value += (hand.cards[i].rank == JOKER)? 15 : 10;
        } else {
            value += hand.cards[i].rank;
        }
    }
    return value;
}

int main() {
    // Initialize the deck
    card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i].suit = i % 4;
        deck[i].rank = i / 4;
    }

    // Shuffle the deck
    shuffle_deck(deck);

    // Deal cards to the players
    hand player1;
    hand player2;
    hand player3;
    hand player4;
    hand player5;
    deal_cards(deck, &player1, 5);
    deal_cards(deck, &player2, 5);
    deal_cards(deck, &player3, 5);
    deal_cards(deck, &player4, 5);
    deal_cards(deck, &player5, 5);

    // Print the hands
    print_hand(player1);
    printf("\n");
    print_hand(player2);
    printf("\n");
    print_hand(player3);
    printf("\n");
    print_hand(player4);
    printf("\n");
    print_hand(player5);

    // Sort the hands by value
    qsort(player1.cards, player1.num_cards, sizeof(player1.cards[0]), compare_cards);
    qsort(player2.cards, player2.num_cards, sizeof(player2.cards[0]), compare_cards);
    qsort(player3.cards, player3.num_cards, sizeof(player3.cards[0]), compare_cards);
    qsort(player4.cards, player4.num_cards, sizeof(player4.cards[0]), compare_cards);
    qsort(player5.cards, player5.num_cards, sizeof(player5.cards[0]), compare_cards);

    // Print the sorted hands
    print_hand(player1);
    printf("\n");
    print_hand(player2);
    printf("\n");
    print_hand(player3);
    printf("\n");
    print_hand(player4);
    printf("\n");
    print_hand(player5);

    // Calculate the winner
    int winner_value = get_value(player1);
    if (winner_value > get_value(player2)) {
        printf("Player 1 wins!\n");
    } else if (winner_value > get_value(player3)) {
        printf("Player 2 wins!\n");
    } else if (winner_value > get_value(player4)) {
        printf("Player 3 wins!\n");
    } else if (winner_value > get_value(player5)) {
        printf("Player 4 wins!\n");
    } else if (get_value(player2) > get_value(player3)) {
        printf("Player 2 wins!\n");
    } else if (get_value(player2) > get_value(player4)) {
        printf("Player 3 wins!\n");
    } else if (get_value(player2) > get_value(player5)) {
        printf("Player 4 wins!\n");
    } else if (get_value(player3) > get_value(player4)) {
        printf("Player 3 wins!\n");
    } else if (get_value(player3) > get_value(player5)) {
        printf("Player 4 wins!\n");
    } else if (get_value(player4) > get_value(player5)) {
        printf("Player 5 wins!\n");
    } else {
        printf("No winner!\n");
    }

    return 0;
}