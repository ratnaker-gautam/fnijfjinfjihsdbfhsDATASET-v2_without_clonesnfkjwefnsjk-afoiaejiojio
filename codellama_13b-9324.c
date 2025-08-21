//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
/*
 * Bingo Simulator
 *
 * A simple Bingo Simulator program written in C
 * by Dennis Ritchie
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_CARD_SIZE 5

// Struct to represent a Bingo card
typedef struct {
    int numbers[BINGO_CARD_SIZE];
    int bingo;
} BingoCard;

// Function to generate a random number between 1 and 99
int get_random_number() {
    return rand() % 99 + 1;
}

// Function to print a Bingo card
void print_bingo_card(BingoCard *card) {
    printf("Bingo Card:\n");
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        printf("%d ", card->numbers[i]);
    }
    printf("\n");
}

// Function to check if a number is on a Bingo card
int check_bingo(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a card has Bingo
int check_bingo_card(BingoCard *card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate 2 Bingo cards
    BingoCard cards[2];
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            cards[i].numbers[j] = get_random_number();
        }
        cards[i].bingo = 0;
    }

    // Print Bingo cards
    print_bingo_card(&cards[0]);
    print_bingo_card(&cards[1]);

    // Draw numbers until a Bingo is called
    int number;
    while (1) {
        number = get_random_number();
        printf("Drawing number: %d\n", number);

        // Check if any cards have Bingo
        for (int i = 0; i < 2; i++) {
            if (check_bingo(&cards[i], number)) {
                cards[i].bingo = 1;
            }
        }

        // Check if all cards have Bingo
        int all_bingo = 1;
        for (int i = 0; i < 2; i++) {
            if (!check_bingo_card(&cards[i])) {
                all_bingo = 0;
            }
        }

        // If all cards have Bingo, end the game
        if (all_bingo) {
            break;
        }
    }

    // Print the winning card
    for (int i = 0; i < 2; i++) {
        if (cards[i].bingo) {
            printf("The winner is: %d\n", i + 1);
            break;
        }
    }

    return 0;
}