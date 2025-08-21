//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: inquisitive
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#define NUM_CARDS 16
#define NUM_PAIRS 8

typedef struct {
    int value;
    bool revealed;
} Card;

void shuffle(Card *cards);
void print_board(Card *cards);
bool is_match(Card *card1, Card *card2);
bool game_over(Card *cards);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the deck of cards
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_PAIRS; i++) {
        cards[2 * i].value = i;
        cards[2 * i + 1].value = i;
    }

    // Shuffle the deck
    shuffle(cards);

    // Print the initial board
    print_board(cards);

    // Main game loop
    while (!game_over(cards)) {
        // Get the user's input
        int card1_index, card2_index;
        printf("Enter the indices of two cards to flip: ");
        scanf("%d %d", &card1_index, &card2_index);

        // Flip the cards
        cards[card1_index].revealed = true;
        cards[card2_index].revealed = true;

        // Print the board
        print_board(cards);

        // Check if the cards are a match
        if (is_match(&cards[card1_index], &cards[card2_index])) {
            printf("Match!\n");
        } else {
            printf("No match.\n");

            // Hide the cards
            cards[card1_index].revealed = false;
            cards[card2_index].revealed = false;
        }
    }

    // Print the final board
    print_board(cards);

    // Congratulate the player
    printf("Congratulations! You won the game!\n");

    return 0;
}

void shuffle(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        // Choose a random index
        int j = rand() % NUM_CARDS;

        // Swap the cards at indices i and j
        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void print_board(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        if (cards[i].revealed) {
            printf("%d ", cards[i].value);
        } else {
            printf("X ");
        }

        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
}

bool is_match(Card *card1, Card *card2) {
    return card1->value == card2->value;
}

bool game_over(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        if (!cards[i].revealed) {
            return false;
        }
    }

    return true;
}