//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define NUM_PLAYERS 2
#define DECK_SIZE 52

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[NUM_CARDS];
    int score;
} Player;

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initialize_deck() {
    char suits[] = {'H', 'D', 'C', 'S'};
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    int index = 0;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

void shuffle_deck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void deal_cards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            players[i].hand[j] = deck[i * NUM_CARDS + j];
        }
        players[i].score = 0; // Reset score for the player.
    }
}

void print_hand(Player player, int player_number) {
    printf("Player %d's hand: ", player_number + 1);
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int evaluate_hand(Player player) {
    int score = 0;

    // Simplified scoring: Higher rank means better score.
    for (int i = 0; i < NUM_CARDS; i++) {
        if (player.hand[i].rank >= '2' && player.hand[i].rank <= '9') {
            score += player.hand[i].rank - '0'; // Numeric cards contribute their value
        } else if (player.hand[i].rank == 'T') {
            score += 10;
        } else if (player.hand[i].rank == 'J') {
            score += 11;
        } else if (player.hand[i].rank == 'Q') {
            score += 12;
        } else if (player.hand[i].rank == 'K') {
            score += 13;
        } else if (player.hand[i].rank == 'A') {
            score += 14; // Ace is highest
        }
    }

    return score;
}

void determine_winner() {
    int highest_score = 0;
    int winner_index = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].score = evaluate_hand(players[i]);
        printf("Player %d score: %d\n", i + 1, players[i].score);
        if (players[i].score > highest_score) {
            highest_score = players[i].score;
            winner_index = i;
        }
    }

    if (winner_index >= 0) {
        printf("The winner is Player %d!\n", winner_index + 1);
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_deck();
    shuffle_deck();
    deal_cards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        print_hand(players[i], i);
    }

    determine_winner();

    return 0;
}