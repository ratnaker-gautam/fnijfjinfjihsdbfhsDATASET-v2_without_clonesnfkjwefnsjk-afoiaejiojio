//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char *suit_names[SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rank_names[RANKS] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initialize_deck(Card deck[]) {
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[suit * RANKS + rank].rank = rank;
            deck[suit * RANKS + rank].suit = suit;
        }
    }
}

void deal_hand(Card deck[], int *deck_pos, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[*deck_pos];
        (*deck_pos)++;
    }
}

void print_card(Card card) {
    printf("%s of %s\n", rank_names[card.rank], suit_names[card.suit]);
}

void print_hand(Player *player) {
    printf("Player's hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        print_card(player->hand[i]);
    }
}

void poker_hand_rank(Player *player) {
    // Simplified hand ranking - just showing hand content
    // In a full implementation, this would evaluate the poker hand (e.g. flush, straight)
    printf("Hand Ranking (simplified):\n");
    print_hand(player);
}

int main() {
    srand(time(NULL));

    Card deck[DECK_SIZE];
    initialize_deck(deck);
    shuffle_deck(deck);

    Player player;
    int deck_pos = 0;

    deal_hand(deck, &deck_pos, &player);
    print_hand(&player);
    poker_hand_rank(&player);

    return 0;
}