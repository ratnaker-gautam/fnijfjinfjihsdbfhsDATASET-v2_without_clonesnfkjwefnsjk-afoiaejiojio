//Code Llama-13B DATASET v1.0 Category: Memory Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct to represent a card
typedef struct {
    int value;
    int suit;
} Card;

// Struct to represent a player
typedef struct {
    char name[30];
    int score;
    Card hand[10];
} Player;

// Function to print a card
void print_card(Card card) {
    switch (card.suit) {
        case 0:
            printf("Spade");
            break;
        case 1:
            printf("Heart");
            break;
        case 2:
            printf("Diamond");
            break;
        case 3:
            printf("Club");
            break;
    }
    printf(" of %d\n", card.value);
}

// Function to shuffle a deck of cards
void shuffle_deck(Card deck[], int deck_size) {
    for (int i = 0; i < deck_size; i++) {
        int random_index = rand() % deck_size;
        Card temp = deck[i];
        deck[i] = deck[random_index];
        deck[random_index] = temp;
    }
}

// Function to deal cards to players
void deal_cards(Player players[], int num_players, Card deck[], int deck_size) {
    int cards_per_player = deck_size / num_players;
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < cards_per_player; j++) {
            players[i].hand[j] = deck[j + i * cards_per_player];
        }
    }
}

// Function to print the cards of a player
void print_player_hand(Player player) {
    for (int i = 0; i < 10; i++) {
        print_card(player.hand[i]);
    }
}

// Function to evaluate the score of a player
void evaluate_score(Player player) {
    int score = 0;
    for (int i = 0; i < 10; i++) {
        score += player.hand[i].value;
    }
    player.score = score;
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the deck of cards
    Card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i].value = i % 13 + 1;
        deck[i].suit = i / 13;
    }

    // Shuffle the deck
    shuffle_deck(deck, 52);

    // Deal the cards to the players
    Player players[4];
    for (int i = 0; i < 4; i++) {
        players[i].name[i] = 'P';
        players[i].score = 0;
        deal_cards(players, 4, deck, 52);
    }

    // Print the cards of each player
    for (int i = 0; i < 4; i++) {
        print_player_hand(players[i]);
    }

    // Evaluate the score of each player
    for (int i = 0; i < 4; i++) {
        evaluate_score(players[i]);
    }

    // Print the score of each player
    for (int i = 0; i < 4; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }

    return 0;
}