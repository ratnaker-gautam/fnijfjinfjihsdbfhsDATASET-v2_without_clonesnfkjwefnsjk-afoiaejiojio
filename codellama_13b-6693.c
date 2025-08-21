//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
/*
 * Bingo Simulator
 *
 * Simulates a Bingo game and checks if a player has won.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 10
#define NUM_BINGO_CALLS 50

// Struct to represent a card
struct card {
    int numbers[25];
    int num_called;
};

// Function to print a card
void print_card(struct card *card) {
    for (int i = 0; i < 25; i++) {
        printf("%d ", card->numbers[i]);
        if (i % 5 == 4) printf("\n");
    }
}

// Function to generate a random number
int rand_num(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to generate a random card
void gen_card(struct card *card) {
    for (int i = 0; i < 25; i++) {
        card->numbers[i] = rand_num(1, 75);
    }
}

// Function to check if a card has been called
int check_card(struct card *card, int called_num) {
    for (int i = 0; i < 25; i++) {
        if (card->numbers[i] == called_num) {
            card->num_called++;
        }
    }
    return card->num_called == 5;
}

// Function to check if a player has won
int check_player(struct card *cards, int num_cards) {
    for (int i = 0; i < num_cards; i++) {
        if (cards[i].num_called == 5) {
            return 1;
        }
    }
    return 0;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize cards and player
    struct card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        gen_card(&cards[i]);
    }
    int player_won = 0;

    // Call numbers and check if player has won
    for (int i = 0; i < NUM_BINGO_CALLS; i++) {
        int called_num = rand_num(1, 75);
        for (int j = 0; j < NUM_CARDS; j++) {
            check_card(&cards[j], called_num);
        }
        player_won = check_player(cards, NUM_CARDS);
        if (player_won) break;
    }

    // Print results
    printf("Player has won: %d\n", player_won);
    for (int i = 0; i < NUM_CARDS; i++) {
        print_card(&cards[i]);
    }

    return 0;
}