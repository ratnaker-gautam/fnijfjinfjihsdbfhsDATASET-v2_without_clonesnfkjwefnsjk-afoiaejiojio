//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the card suits and ranks.
char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

// Define the number of cards in a deck.
#define NUM_CARDS 52

// Define the number of players.
#define NUM_PLAYERS 4

// Define the size of the hand.
#define HAND_SIZE 5

// Create a structure to represent a card.
typedef struct card {
    char *suit;
    char *rank;
} card;

// Create a structure to represent a player.
typedef struct player {
    card hand[HAND_SIZE];
    int hand_rank;
} player;

// Create a function to generate a random card.
card generate_card() {
    card new_card;
    new_card.suit = suits[rand() % 4];
    new_card.rank = ranks[rand() % 13];
    return new_card;
}

// Create a function to add a card to a player's hand.
void add_card_to_hand(player *player, card card) {
    player->hand[player->hand_rank] = card;
    player->hand_rank++;
}

// Create a function to compare two players' hands.
int compare_hands(player *player1, player *player2) {
    // Compare the hands' ranks.
    if (player1->hand_rank > player2->hand_rank) {
        return 1;
    } else if (player1->hand_rank < player2->hand_rank) {
        return -1;
    } else {
        // If the hands' ranks are equal, compare the cards' ranks.
        for (int i = 0; i < HAND_SIZE; i++) {
            if (player1->hand[i].rank > player2->hand[i].rank) {
                return 1;
            } else if (player1->hand[i].rank < player2->hand[i].rank) {
                return -1;
            }
        }
        // If the hands' ranks and cards' ranks are equal, the hands are tied.
        return 0;
    }
}

// Create a function to play a poker game.
void play_poker() {
    // Create a deck of cards.
    card deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i] = generate_card();
    }

    // Shuffle the deck.
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Create the players.
    player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].hand_rank = 0;
    }

    // Deal the cards.
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < NUM_PLAYERS; j++) {
            add_card_to_hand(&players[j], deck[i * NUM_PLAYERS + j]);
        }
    }

    // Find the winning player.
    player winning_player;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (i == 0) {
            winning_player = players[i];
        } else {
            int result = compare_hands(&winning_player, &players[i]);
            if (result < 0) {
                winning_player = players[i];
            }
        }
    }

    // Print the winning player's hand.
    printf("The winning player's hand is:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", winning_player.hand[i].rank, winning_player.hand[i].suit);
    }
}

// Main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Play the poker game.
    play_poker();

    return 0;
}