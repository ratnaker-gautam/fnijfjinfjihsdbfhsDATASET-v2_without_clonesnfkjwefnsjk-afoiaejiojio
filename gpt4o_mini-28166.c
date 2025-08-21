//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5

typedef struct {
    char *name;
    int card;
} Player;

void shuffle_deck(int deck[], int size);
void deal_cards(int deck[], Player *player1, Player *player2);
void display_hands(Player player1, Player player2);
int determine_winner(Player player1, Player player2);

int main() {
    srand((unsigned int)time(NULL)); // Seed the random number generator
    int deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i] = i; // Initialize the deck
    }

    Player player1 = { "Player 1", 0 };
    Player player2 = { "Dealer", 0 };

    // Shuffle the deck
    shuffle_deck(deck, 52);

    // Deal cards
    deal_cards(deck, &player1, &player2);

    // Display player hands
    display_hands(player1, player2);

    // Determine the winner
    int winner = determine_winner(player1, player2);
    if (winner == 1) {
        printf("%s wins!\n", player1.name);
    } else if (winner == 2) {
        printf("%s wins!\n", player2.name);
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}

void shuffle_deck(int deck[], int size) {
    for (int i = 0; i < size; i++) {
        int r = rand() % size;
        int temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(int deck[], Player *player1, Player *player2) {
    // Draw two cards for each player
    player1->card = deck[0] % 13 + 1; // Value from 1-13
    player2->card = deck[1] % 13 + 1; // Value from 1-13
}

void display_hands(Player player1, Player player2) {
    printf("%s's card: %d\n", player1.name, player1.card);
    printf("%s's card: %d\n", player2.name, player2.card);
}

int determine_winner(Player player1, Player player2) {
    if (player1.card > player2.card) {
        return 1; // Player 1 wins
    } else if (player1.card < player2.card) {
        return 2; // Player 2 wins
    } else {
        return 0; // Tie
    }
}