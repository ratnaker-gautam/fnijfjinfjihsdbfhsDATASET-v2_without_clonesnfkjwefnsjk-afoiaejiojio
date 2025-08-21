//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BINGO_CARDS 10
#define MAX_BINGO_NUMBERS 25

// Struct to store bingo card
typedef struct {
    int numbers[MAX_BINGO_NUMBERS];
    int marked[MAX_BINGO_NUMBERS];
} BingoCard;

// Function to generate random number
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to mark bingo card
void mark_bingo_card(BingoCard *card, int number) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
        }
    }
}

// Function to check if bingo card has bingo
int has_bingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (card->marked[i * 5 + j]) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (card->marked[j * 5 + i]) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check diagonals
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (card->marked[i * 5 + i]) {
            count++;
        }
    }
    if (count == 5) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < 5; i++) {
        if (card->marked[i * 5 + (4 - i)]) {
            count++;
        }
    }
    if (count == 5) {
        return 1;
    }

    return 0;
}

// Function to print bingo card
void print_bingo_card(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->marked[i * 5 + j]) {
                printf("B ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate bingo numbers
    int numbers[MAX_BINGO_NUMBERS];
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        numbers[i] = generate_random_number(1, 75);
    }

    // Generate bingo cards
    BingoCard cards[MAX_BINGO_CARDS];
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
            cards[i].numbers[j] = numbers[j];
            cards[i].marked[j] = 0;
        }
    }

    // Play bingo
    int number;
    while (1) {
        // Draw number
        number = generate_random_number(1, 75);

        // Mark cards
        for (int i = 0; i < MAX_BINGO_CARDS; i++) {
            mark_bingo_card(&cards[i], number);
        }

        // Check for bingo
        for (int i = 0; i < MAX_BINGO_CARDS; i++) {
            if (has_bingo(&cards[i])) {
                printf("Bingo!\n");
                print_bingo_card(&cards[i]);
                return 0;
            }
        }
    }

    return 0;
}