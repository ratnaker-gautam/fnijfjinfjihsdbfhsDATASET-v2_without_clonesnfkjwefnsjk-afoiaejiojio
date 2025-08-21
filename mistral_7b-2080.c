//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 3
#define NUM_NUMBERS 25

void print_bingo_card(int card[5][5]);
int is_number_in_card(int card[5][5], int number);

int main() {
    srand(time(NULL));

    int cards[NUM_CARDS][5][5];
    int numbers[NUM_NUMBERS];

    // Initialize Bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i][j][k] = rand() % 26 + 1;
            }
        }
    }

    // Initialize random numbers
    for (int i = 0; i < NUM_NUMBERS; i++) {
        numbers[i] = rand() % 26 + 1;
    }

    printf("Bingo Cards:\n");

    // Print Bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Card %d:\n", i + 1);
        print_bingo_card(cards[i]);
        printf("\n");
    }

    printf("Random Numbers:\n");

    // Check for matches
    for (int i = 0; i < NUM_NUMBERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            if (is_number_in_card(cards[j], numbers[i])) {
                printf("Card %d number %d matches random number %d\n", j + 1, numbers[i], numbers[i]);
                break;
            }
        }
    }

    return 0;
}

void print_bingo_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int is_number_in_card(int card[5][5], int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}