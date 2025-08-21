//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

// Function to shuffle a deck of cards
void shuffle_deck(int deck[52]) {
    int i, j;
    for (i = 0; i < 52; i++) {
        j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal a card from a shuffled deck
int deal_card(int deck[52]) {
    int card = deck[0];
    deck[0] = deck[51];
    deck[51] = card;
    return card;
}

// Function to print a card
void print_card(int card) {
    char suit = (card / 13) + 'A';
    char rank = (card % 13) + '2';
    printf("%c%d\n", suit, rank);
}

// Function to play a hand of poker
void play_hand(int deck[52]) {
    // Shuffle the deck
    shuffle_deck(deck);

    // Deal 5 cards to each player
    int player1[5] = {0};
    int player2[5] = {0};
    for (int i = 0; i < 5; i++) {
        int card = deal_card(deck);
        player1[i] = card;
        player2[i] = card;
    }

    // Print the cards
    printf("Player 1: ");
    for (int i = 0; i < 5; i++) {
        print_card(player1[i]);
    }
    printf("\nPlayer 2: ");
    for (int i = 0; i < 5; i++) {
        print_card(player2[i]);
    }

    // Compare the hands and print the winner
    bool player1_wins = true;
    bool player2_wins = true;
    for (int i = 0; i < 5; i++) {
        if (player1[i] > player2[i]) {
            player1_wins = false;
        } else if (player1[i] < player2[i]) {
            player2_wins = false;
        }
    }
    if (player1_wins && player2_wins) {
        printf("It's a tie!\n");
    } else if (player1_wins) {
        printf("Player 1 wins!\n");
    } else if (player2_wins) {
        printf("Player 2 wins!\n");
    }
}

// Function to play a game of poker
void play_game(int deck[52]) {
    // Deal 5 cards to each player
    int player1[5] = {0};
    int player2[5] = {0};
    for (int i = 0; i < 5; i++) {
        int card = deal_card(deck);
        player1[i] = card;
        player2[i] = card;
    }

    // Print the cards
    printf("Player 1: ");
    for (int i = 0; i < 5; i++) {
        print_card(player1[i]);
    }
    printf("\nPlayer 2: ");
    for (int i = 0; i < 5; i++) {
        print_card(player2[i]);
    }

    // Compare the hands and print the winner
    bool player1_wins = true;
    bool player2_wins = true;
    for (int i = 0; i < 5; i++) {
        if (player1[i] > player2[i]) {
            player1_wins = false;
        } else if (player1[i] < player2[i]) {
            player2_wins = false;
        }
    }
    if (player1_wins && player2_wins) {
        printf("It's a tie!\n");
    } else if (player1_wins) {
        printf("Player 1 wins!\n");
    } else if (player2_wins) {
        printf("Player 2 wins!\n");
    }
}

int main() {
    // Create a deck of cards
    int deck[52] = {0};
    for (int i = 0; i < 52; i++) {
        deck[i] = i + 1;
    }

    // Play a game of poker
    play_game(deck);

    return 0;
}