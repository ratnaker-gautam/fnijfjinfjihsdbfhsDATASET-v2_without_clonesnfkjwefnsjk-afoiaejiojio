//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

typedef struct Card {
    int value;
    char suit;
} Card;

void deal_cards(Card* hands[], int num_players, Card deck[], int deck_size) {
    for (int i = 0; i < num_players; i++) {
        hands[i] = malloc(sizeof(Card) * 5);
        for (int j = 0; j < 5; j++) {
            hands[i][j] = deck[deck_size--];
        }
    }
}

void print_hand(Card* hand, int size) {
    for (int i = 0; i < size; i++) {
        switch (hand[i].value) {
            case 1: printf("Ace of "); break;
            case 11: printf("Jack of "); break;
            case 12: printf("Queen of "); break;
            case 13: printf("King of "); break;
            case 14: printf("Ace of Spades"); break;
            case 15: printf("Jack of Spades"); break;
            case 16: printf("Queen of Spades"); break;
            case 17: printf("King of Spades"); break;
            default: printf("%d of ", hand[i].value);
                switch (hand[i].suit) {
                    case 'S': printf("Spades"); break;
                    case 'C': printf("Clubs"); break;
                    case 'D': printf("Diamonds"); break;
                    case 'H': printf("Hearts"); break;
                }
        }
        if (i < size - 1) printf(", ");
    }
    printf("\n");
}

void shuffle_deck(Card deck[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int main() {
    int num_players = 4;
    Card deck[52];
    Card* hands[num_players];

    for (int i = 0; i < 52; i++) {
        deck[i].value = i % 13 + 1;
        deck[i].suit = (i < 13) ? 'S' : ((i % 13 == 0) ? 'S' : ((i % 13 == 1) ? 'C' : ((i % 13 == 2) ? 'D' : 'H')));
    }

    shuffle_deck(deck, 52);

    deal_cards(hands, num_players, deck, 52);

    for (int i = 0; i < num_players; i++) {
        printf("Player %d: ", i + 1);
        print_hand(hands[i], 5);
    }

    free(hands);

    return 0;
}

// In a surrealist poker game, the cards may come alive and dance around the table,
// or form strange shapes and patterns, or even whisper secrets to each other.
// In this simple implementation, we just print out the hands in a slightly more
// poetic way than usual.