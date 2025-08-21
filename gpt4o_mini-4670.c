//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initialize_deck() {
    int index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[index].rank = (char *)ranks[r];
            deck[index].suit = (char *)suits[s];
            index++;
        }
    }
}

void shuffle_deck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards() {
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int h = 0; h < HAND_SIZE; h++) {
            players[p].hand[h] = deck[p * HAND_SIZE + h];
        }
    }
}

void print_hand(Player player, int player_num) {
    printf("Player %d's hand:\n", player_num + 1);
    for (int h = 0; h < HAND_SIZE; h++) {
        printf("%s of %s\n", player.hand[h].rank, player.hand[h].suit);
    }
}

int evaluate_hand(Player player) {
    // Simplified evaluation: just count the number of Aces
    int ace_count = 0;
    for (int h = 0; h < HAND_SIZE; h++) {
        if (strcmp(player.hand[h].rank, "A") == 0) {
            ace_count++;
        }
    }
    return ace_count;
}

void determine_winner() {
    int max_score = -1;
    int winner = -1;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        int score = evaluate_hand(players[p]);
        printf("Player %d score: %d\n", p + 1, score);
        if (score > max_score) {
            max_score = score;
            winner = p;
        }
    }
    printf("The winner is Player %d!\n", winner + 1);
}

int main() {
    initialize_deck();
    shuffle_deck();
    deal_cards();

    for (int p = 0; p < NUM_PLAYERS; p++) {
        print_hand(players[p], p);
    }

    determine_winner();
    return 0;
}