//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define NUM_CARDS_PER_HAND 5

typedef struct {
    int rank;
    char suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS_PER_HAND];
} Player;

void print_card(Card card) {
    char rank_char;
    switch (card.rank) {
        case 11: rank_char = 'J'; break;
        case 12: rank_char = 'Q'; break;
        case 13: rank_char = 'K'; break;
        case 14: rank_char = 'A'; break;
        default: rank_char = '0' + card.rank; break;
    }
    printf("%c%c ", rank_char, card.suit);
}

void print_hand(Player player) {
    for (int i = 0; i < NUM_CARDS_PER_HAND; i++) {
        print_card(player.hand[i]);
    }
    printf("\n");
}

void shuffle_deck(Card deck[]) {
    srand(time(NULL));
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_hands(Card deck[], Player players[]) {
    int card_index = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_PER_HAND; j++) {
            players[i].hand[j] = deck[card_index++];
        }
    }
}

int compare_hands(Player player1, Player player2) {
    // Rank the hands
    int player1_rank = 0;
    int player2_rank = 0;
    for (int i = 0; i < NUM_CARDS_PER_HAND; i++) {
        if (player1.hand[i].rank > player2.hand[i].rank) {
            player1_rank++;
        } else if (player2.hand[i].rank > player1.hand[i].rank) {
            player2_rank++;
        }
    }

    // Return the winner
    if (player1_rank > player2_rank) {
        return 1;
    } else if (player2_rank > player1_rank) {
        return 2;
    } else {
        return 0;
    }
}

int main() {
    // Initialize the deck
    Card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i].rank = i % 13 + 2;
        deck[i].suit = i / 13 + 'C';
    }

    // Shuffle the deck
    shuffle_deck(deck);

    // Deal the hands
    Player players[NUM_PLAYERS];
    deal_hands(deck, players);

    // Print the hands
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        print_hand(players[i]);
    }

    // Compare the hands
    int winner = 0;
    for (int i = 1; i < NUM_PLAYERS; i++) {
        int result = compare_hands(players[0], players[i]);
        if (result == 1) {
            winner = 1;
        } else if (result == 2) {
            winner = i + 1;
        }
    }

    // Print the winner
    if (winner == 0) {
        printf("It's a draw!\n");
    } else {
        printf("Player %d wins!\n", winner);
    }

    return 0;
}