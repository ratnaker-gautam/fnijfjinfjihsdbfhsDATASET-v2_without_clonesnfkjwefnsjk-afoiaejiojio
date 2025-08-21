//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initialize_deck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            deck[index].rank = (char *)ranks[rank];
            deck[index].suit = (char *)suits[suit];
            index++;
        }
    }
}

void shuffle_deck() {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards() {
    for (int player = 0; player < NUM_PLAYERS; player++) {
        for (int card = 0; card < HAND_SIZE; card++) {
            players[player].hand[card] = deck[player * HAND_SIZE + card];
        }
    }
}

void print_hand(Player player, int player_number) {
    printf("Player %d's hand:\n", player_number + 1);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initialize_deck();
    shuffle_deck();
    deal_cards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        print_hand(players[i], i);
    }

    // Here, you can implement game logic for comparing hands,
    // betting, etc. This demo focuses on dealing and displaying

    // Example of basic comparison functionality (not fully implemented):
    // You could extend the game by adding a function to compare the hands.
    
    return 0;
}