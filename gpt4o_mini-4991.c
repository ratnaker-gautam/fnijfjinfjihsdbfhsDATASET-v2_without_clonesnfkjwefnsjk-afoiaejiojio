//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

void initialize_deck(Card deck[]) {
    char suits[] = {'H', 'D', 'S', 'C'}; // Hearts, Diamonds, Spades, Clubs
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

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_hands(Card deck[], Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Initialize score to zero
    }
}

void print_hand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void calculate_score(Player* player) {
    // For simplicity, we'll just sum the values of the cards for scoring
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        char rank = player->hand[i].rank;
        if (rank >= '2' && rank <= '9') {
            score += (rank - '0'); // Convert char to integer
        } else if (rank == 'T') {
            score += 10;
        } else if (rank == 'J') {
            score += 11;
        } else if (rank == 'Q') {
            score += 12;
        } else if (rank == 'K') {
            score += 13;
        } else if (rank == 'A') {
            score += 14; // Ace high
        }
    }
    player->score = score;
}

void determine_winner(Player players[], int num_players) {
    int max_score = 0;
    int winner_index = -1;

    for (int i = 0; i < num_players; i++) {
        printf("Player %d score: %d\n", i + 1, players[i].score);
      if (players[i].score > max_score) {
            max_score = players[i].score;
            winner_index = i;
        }
    }
    printf("Surprise! The winner is Player %d with a score of %d!\n", winner_index + 1, max_score);
}

void free_memory(Player* players) {
    // Since we're using stack memory, this function isn't truly necessary,
    // But included here for completeness.
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    initialize_deck(deck);
    shuffle_deck(deck);
    deal_hands(deck, players, NUM_PLAYERS);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        print_hand(players[i]);
        calculate_score(&players[i]);
    }

    determine_winner(players, NUM_PLAYERS);
    free_memory(players);

    return 0;
}