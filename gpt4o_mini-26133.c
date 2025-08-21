//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define CARDS_PER_HAND 5
#define DECK_SIZE 52

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[CARDS_PER_HAND];
    int score;
} Player;

Card deck[DECK_SIZE];
int top_card = 0;

void shuffle_deck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = "SHDC"[rand() % 4]; // S: Spades, H: Hearts, D: Diamonds, C: Clubs
        deck[i].rank = "23456789TJQKA"[rand() % 13]; // Ranks from 2 to Ace
    }
    // Shuffling
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < CARDS_PER_HAND; j++) {
            players[i].hand[j] = deck[top_card++];
        }
    }
}

void print_card(Card card) {
    printf("%c%c ", card.rank, card.suit);
}

void print_hand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        print_card(player.hand[i]);
    }
    printf("\n");
}

int calculate_score(Player player) {
    int score = 0;
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        char rank = player.hand[i].rank;
        if (rank >= '2' && rank <= '9') {
            score += rank - '0'; // Convert char to int
        } else if (rank == 'T' || rank == 'J' || rank == 'Q' || rank == 'K') {
            score += 10; // All face cards are worth 10
        } else if (rank == 'A') {
            score += 11; // Ace will be 11 for this game
        }
    }
    return score;
}

int main() {
    srand(time(NULL));
    
    Player players[MAX_PLAYERS];
    int num_players = 3; // For a surprised twist, let’s fix it at 3 players!
    
    shuffle_deck();
    deal_cards(players, num_players);

    // Calculate scores and print hands
    for (int i = 0; i < num_players; i++) {
        players[i].score = calculate_score(players[i]);
        printf("Player %d: ", i + 1);
        print_hand(players[i]);
        printf("Score: %d\n", players[i].score);
    }

    // Surprise result announcement!
    int highest_score = 0;
    int winner = -1;

    for (int i = 0; i < num_players; i++) {
        if (players[i].score > highest_score) {
            highest_score = players[i].score;
            winner = i + 1; // Players are numbered from 1
        }
    }

    printf("\nSurprise! The winner is Player %d with a score of %d!\n", winner, highest_score);
    
    return 0;
}