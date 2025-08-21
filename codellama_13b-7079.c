//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define NUM_BINGO_CARDS 5
#define NUM_BINGO_NUMBERS 25

// Struct to represent a Bingo card
typedef struct {
    bool numbers[NUM_BINGO_NUMBERS];
} BingoCard;

// Function to generate a random number between 1 and 75
int generate_random_number() {
    return (rand() % 75) + 1;
}

// Function to check if a Bingo card has been completed
bool check_bingo(BingoCard *card) {
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        if (!card->numbers[i]) {
            return false;
        }
    }
    return true;
}

// Function to print a Bingo card
void print_card(BingoCard *card) {
    printf(" 1 | 2 | 3 \n");
    printf("---------\n");
    printf(" 4 | 5 | 6 \n");
    printf("---------\n");
    printf(" 7 | 8 | 9 \n");
}

// Function to play a game of Bingo
void play_bingo() {
    // Initialize the Bingo cards
    BingoCard cards[NUM_BINGO_CARDS];
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_NUMBERS; j++) {
            cards[i].numbers[j] = false;
        }
    }

    // Generate the random numbers
    int numbers[NUM_BINGO_NUMBERS];
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        numbers[i] = generate_random_number();
    }

    // Print the Bingo cards
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        printf("Bingo Card %d:\n", i + 1);
        print_card(&cards[i]);
        printf("\n");
    }

    // Mark the numbers on the Bingo cards
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        for (int j = 0; j < NUM_BINGO_CARDS; j++) {
            if (numbers[i] == j + 1) {
                cards[j].numbers[i] = true;
            }
        }
    }

    // Check if a Bingo card has been completed
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        if (check_bingo(&cards[i])) {
            printf("Bingo! Card %d has been completed.\n", i + 1);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    play_bingo();
    return 0;
}