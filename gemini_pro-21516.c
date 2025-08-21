//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: unmistakable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

enum Suits {
    HEARTS,
    DIAMONDS,
    SPADES,
    CLUBS
};

enum Ranks {
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
};

struct Card {
    enum Ranks rank;
    enum Suits suit;
};

struct Hand {
    struct Card cards[5];
};

void print_hand(struct Hand hand) {
    for (int i = 0; i < 5; i++) {
        switch (hand.cards[i].rank) {
            case TWO:
                printf("Two of ");
                break;
            case THREE:
                printf("Three of ");
                break;
            case FOUR:
                printf("Four of ");
                break;
            case FIVE:
                printf("Five of ");
                break;
            case SIX:
                printf("Six of ");
                break;
            case SEVEN:
                printf("Seven of ");
                break;
            case EIGHT:
                printf("Eight of ");
                break;
            case NINE:
                printf("Nine of ");
                break;
            case TEN:
                printf("Ten of ");
                break;
            case JACK:
                printf("Jack of ");
                break;
            case QUEEN:
                printf("Queen of ");
                break;
            case KING:
                printf("King of ");
                break;
            case ACE:
                printf("Ace of ");
                break;
        }

        switch (hand.cards[i].suit) {
            case HEARTS:
                printf("Hearts\n");
                break;
            case DIAMONDS:
                printf("Diamonds\n");
                break;
            case SPADES:
                printf("Spades\n");
                break;
            case CLUBS:
                printf("Clubs\n");
                break;
        }
    }
}

int main() {
    struct Hand hand;

    hand.cards[0].rank = TWO;
    hand.cards[0].suit = HEARTS;

    hand.cards[1].rank = THREE;
    hand.cards[1].suit = DIAMONDS;

    hand.cards[2].rank = FOUR;
    hand.cards[2].suit = SPADES;

    hand.cards[3].rank = FIVE;
    hand.cards[3].suit = CLUBS;

    hand.cards[4].rank = ACE;
    hand.cards[4].suit = HEARTS;

    print_hand(hand);

    return 0;
}