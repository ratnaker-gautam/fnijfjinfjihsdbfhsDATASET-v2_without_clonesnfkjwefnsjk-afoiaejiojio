//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
/*
 * C Bingo Simulator
 *
 * Generates a random Bingo card and plays a game of Bingo.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_CARD_SIZE 5

// Structure to represent a Bingo card
struct bingo_card {
    int numbers[BINGO_CARD_SIZE][BINGO_CARD_SIZE];
};

// Function to generate a random Bingo card
struct bingo_card generate_random_bingo_card() {
    struct bingo_card card;
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            card.numbers[i][j] = rand() % 100 + 1;
        }
    }
    return card;
}

// Function to check if a number is in a Bingo card
int check_bingo(struct bingo_card card, int number) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            if (card.numbers[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to print a Bingo card
void print_bingo_card(struct bingo_card card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to play a game of Bingo
void play_bingo() {
    struct bingo_card card = generate_random_bingo_card();
    int number = 0;
    while (number < 100) {
        number = rand() % 100 + 1;
        if (check_bingo(card, number)) {
            printf("BINGO! The number is %d\n", number);
            break;
        }
    }
    print_bingo_card(card);
}

int main() {
    srand(time(NULL));
    play_bingo();
    return 0;
}