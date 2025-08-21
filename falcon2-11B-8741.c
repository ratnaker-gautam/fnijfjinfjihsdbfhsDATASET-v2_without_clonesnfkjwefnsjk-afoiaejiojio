//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to print the deck of cards
void print_deck() {
    printf("Deck of cards:\n");
    for (int i = 0; i < 52; i++) {
        printf("%c %c %c %c %c %c %c %c\n", 'A' + i / 4, 'A' + i % 4, 'A' + (i + 1) / 4, 'A' + (i + 1) % 4, 'A' + (i + 2) / 4, 'A' + (i + 2) % 4, 'A' + (i + 3) / 4, 'A' + (i + 3) % 4);
    }
}

// Function to shuffle the deck of cards
void shuffle_deck(int *deck, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal a card from the deck
int deal_card(int *deck, int size) {
    int card = deck[0];
    deck[0] = deck[size - 1];
    deck[size - 1] = card;
    return card;
}

// Function to check if two cards are equal
int is_equal(int card1, int card2) {
    return card1 == card2;
}

// Function to play a round of poker
void play_round() {
    // Create an array to hold the deck of cards
    int deck[52];

    // Initialize the deck of cards
    for (int i = 0; i < 52; i++) {
        deck[i] = i + 1;
    }

    // Shuffle the deck of cards
    shuffle_deck(deck, 52);

    // Deal five cards to each player
    int player1[5];
    int player2[5];
    for (int i = 0; i < 5; i++) {
        player1[i] = deal_card(deck, 52);
        player2[i] = deal_card(deck, 52);
    }

    // Print the cards for player 1
    printf("Player 1's cards: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", player1[i]);
    }
    printf("\n");

    // Print the cards for player 2
    printf("Player 2's cards: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", player2[i]);
    }
    printf("\n");

    // Check if player 1 has a straight
    int player1_straight[5];
    for (int i = 0; i < 5; i++) {
        player1_straight[i] = player1[i];
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (is_equal(player1_straight[i], player1_straight[j]) && is_equal(player1_straight[i], player1_straight[j])) {
                if (is_equal(player1_straight[i + 1], player1_straight[j]) && is_equal(player1_straight[i + 1], player1_straight[j])) {
                    printf("Player 1 has a straight!\n");
                    break;
                }
            }
        }
    }

    // Check if player 2 has a straight
    int player2_straight[5];
    for (int i = 0; i < 5; i++) {
        player2_straight[i] = player2[i];
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (is_equal(player2_straight[i], player2_straight[j]) && is_equal(player2_straight[i], player2_straight[j])) {
                if (is_equal(player2_straight[i + 1], player2_straight[j]) && is_equal(player2_straight[i + 1], player2_straight[j])) {
                    printf("Player 2 has a straight!\n");
                    break;
                }
            }
        }
    }

    // Check if player 1 has a flush
    int player1_flush[5];
    for (int i = 0; i < 5; i++) {
        player1_flush[i] = player1[i];
    }
    for (int i = 0; i < 5; i++) {
        if (player1_flush[i]!= 0) {
            break;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (player1_flush[i] == player1_flush[j]) {
                if (player1_flush[i + 1] == player1_flush[j]) {
                    if (player1_flush[i + 2] == player1_flush[j]) {
                        if (player1_flush[i + 3] == player1_flush[j]) {
                            printf("Player 1 has a flush!\n");
                            break;
                        }
                    }
                }
            }
        }
    }

    // Check if player 2 has a flush
    int player2_flush[5];
    for (int i = 0; i < 5; i++) {
        player2_flush[i] = player2[i];
    }
    for (int i = 0; i < 5; i++) {
        if (player2_flush[i]!= 0) {
            break;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (player2_flush[i] == player2_flush[j]) {
                if (player2_flush[i + 1] == player2_flush[j]) {
                    if (player2_flush[i + 2] == player2_flush[j]) {
                        if (player2_flush[i + 3] == player2_flush[j]) {
                            printf("Player 2 has a flush!\n");
                            break;
                        }
                    }
                }
            }
        }
    }

    // Check if player 1 has a pair
    int player1_pair[5];
    for (int i = 0; i < 5; i++) {
        player1_pair[i] = player1[i];
    }
    for (int i = 0; i < 5; i++) {
        if (player1_pair[i]!= 0) {
            break;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (player1_pair[i] == player1_pair[j]) {
                if (player1_pair[i + 1] == player1_pair[j]) {
                    if (player1_pair[i + 2] == player1_pair[j]) {
                        if (player1_pair[i + 3] == player1_pair[j]) {
                            printf("Player 1 has a pair!\n");
                            break;
                        }
                    }
                }
            }
        }
    }

    // Check if player 2 has a pair
    int player2_pair[5];
    for (int i = 0; i < 5; i++) {
        player2_pair[i] = player2[i];
    }
    for (int i = 0; i < 5; i++) {
        if (player2_pair[i]!= 0) {
            break;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (player2_pair[i] == player2_pair[j]) {
                if (player2_pair[i + 1] == player2_pair[j]) {
                    if (player2_pair[i + 2] == player2_pair[j]) {
                        if (player2_pair[i + 3] == player2_pair[j]) {
                            printf("Player 2 has a pair!\n");
                            break;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int n_rounds = 1;
    int n_players = 2;

    print_deck();

    for (int i = 0; i < n_rounds; i++) {
        int player1_score = 0;
        int player2_score = 0;

        for (int j = 0; j < n_players; j++) {
            play_round();
            if (j == 0) {
                player1_score += 1;
            } else {
                player2_score += 1;
            }
        }

        printf("Round %d:\n", i + 1);
        printf("Player 1's score: %d\n", player1_score);
        printf("Player 2's score: %d\n", player2_score);
    }

    return 0;
}