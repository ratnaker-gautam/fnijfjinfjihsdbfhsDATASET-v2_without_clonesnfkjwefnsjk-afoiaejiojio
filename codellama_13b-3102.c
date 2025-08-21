//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
/*
 * Bingo Simulator in a Romeo and Juliet style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define NUM_BINGO_CELLS 25
#define MAX_NAME_LEN 25

// Structure to represent a Bingo card
struct card {
    char name[MAX_NAME_LEN];
    int numbers[NUM_BINGO_CELLS];
};

// Function to generate a random number between 1 and 75
int get_random_number() {
    return rand() % 75 + 1;
}

// Function to check if a number is in a card
int check_number(struct card* card, int number) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a card has bingo
int check_bingo(struct card* card) {
    int horizontal_bingo = 0;
    int vertical_bingo = 0;
    int diagonal_bingo = 0;

    // Check horizontal bingo
    for (int i = 0; i < NUM_BINGO_CELLS; i += 5) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (check_number(card, card->numbers[i + j])) {
                count++;
            }
        }
        if (count == 5) {
            horizontal_bingo = 1;
            break;
        }
    }

    // Check vertical bingo
    for (int i = 0; i < NUM_BINGO_CELLS; i += 5) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (check_number(card, card->numbers[i + j])) {
                count++;
            }
        }
        if (count == 5) {
            vertical_bingo = 1;
            break;
        }
    }

    // Check diagonal bingo
    int count = 0;
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (check_number(card, card->numbers[i])) {
            count++;
        }
    }
    if (count == 5) {
        diagonal_bingo = 1;
    }

    return horizontal_bingo || vertical_bingo || diagonal_bingo;
}

// Function to generate a card
void generate_card(struct card* card) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        card->numbers[i] = get_random_number();
    }
}

int main() {
    srand(time(NULL));

    // Initialize cards
    struct card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        generate_card(&cards[i]);
    }

    // Draw numbers
    int drawn_numbers[NUM_BINGO_CELLS];
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        drawn_numbers[i] = get_random_number();
    }

    // Check for bingo
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            if (check_number(&cards[i], drawn_numbers[j])) {
                printf("Bingo! %s has won!\n", cards[i].name);
                return 0;
            }
        }
    }

    printf("No one has won.\n");
    return 0;
}