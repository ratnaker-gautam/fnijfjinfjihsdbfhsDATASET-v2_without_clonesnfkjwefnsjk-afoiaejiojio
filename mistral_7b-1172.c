//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARD_SIZE 5
#define NUMBERS_PER_LINE 5

// Unique bingo number generator algorithm
unsigned int bingo_number_generator(void) {
    unsigned int seed = 12345;
    unsigned int number;

    seed = seed * 16807 % 2147483647;
    number = (seed - 1) % 75 + 1;

    return number;
}

// Function to print bingo card
void print_card(unsigned int *card) {
    int i, j;

    for (i = 0; i < CARD_SIZE; i++) {
        printf("\nLine %d: ", i + 1);
        for (j = 0; j < NUMBERS_PER_LINE; j++) {
            printf(" %d ", card[i * NUMBERS_PER_LINE + j]);
        }
    }
}

// Function to generate random bingo card
void generate_card(unsigned int *card) {
    int i, j, num;

    srand(time(NULL));

    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < NUMBERS_PER_LINE; j++) {
            do {
                num = bingo_number_generator();
            } while (in_array(num, card, CARD_SIZE * NUMBERS_PER_LINE));

            card[i * NUMBERS_PER_LINE + j] = num;
        }
    }
}

// Function to check if number is in array
int in_array(unsigned int number, unsigned int *array, size_t array_size) {
    size_t i;

    for (i = 0; i < array_size; i++) {
        if (array[i] == number) {
            return 1;
        }
    }

    return 0;
}

// Global variables
unsigned int caller_number;
unsigned int player_card[CARD_SIZE][NUMBERS_PER_LINE];

int main() {
    int i, j, bingo = 0;

    // Initialize player's card
    generate_card((unsigned int *)player_card);
    print_card((unsigned int *)player_card);

    // Game loop
    for (i = 1; i <= 75 && !bingo; i++) {
        caller_number = bingo_number_generator();
        printf("\nBingo caller: %d", caller_number);

        for (j = 0; j < CARD_SIZE; j++) {
            for (int k = 0; k < NUMBERS_PER_LINE; k++) {
                if (player_card[j][k] == caller_number) {
                    printf("\nPlayer %d has bingo!", caller_number);
                    bingo = 1;
                    break;
                }
            }
            if (bingo) break;
        }

        if (!bingo) printf("\nNumber %d not in player's card", caller_number);
    }

    return 0;
}