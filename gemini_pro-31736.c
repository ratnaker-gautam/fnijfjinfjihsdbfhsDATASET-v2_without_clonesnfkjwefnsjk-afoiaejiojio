//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: futuristic
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 5

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
    int best_hand;
    int best_hand_rank;
} Hand;

typedef struct {
    Hand hands[NUM_PLAYERS];
    Card deck[DECK_SIZE];
} Game;

void shuffle_deck(Game *game) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = game->deck[i];
        game->deck[i] = game->deck[r];
        game->deck[r] = temp;
    }
}

void deal_hands(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            game->hands[i].cards[j] = game->deck[i * HAND_SIZE + j];
        }
    }
}

void print_hand(Hand *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", 
            hand->cards[i].rank == 0 ? "Ace":
            hand->cards[i].rank == 10 ? "Jack":
            hand->cards[i].rank == 11 ? "Queen":
            hand->cards[i].rank == 12 ? "King":
            "nothing special",
            hand->cards[i].suit == 0 ? "Spades":
            hand->cards[i].suit == 1 ? "Hearts":
            hand->cards[i].suit == 2 ? "Diamonds":
            "Clubs"
        );
    }
}

int main() {
    srand(time(NULL));
    Game game;

    shuffle_deck(&game);
    deal_hands(&game);

    print_hand(&game.hands[0]);

    return 0;
}