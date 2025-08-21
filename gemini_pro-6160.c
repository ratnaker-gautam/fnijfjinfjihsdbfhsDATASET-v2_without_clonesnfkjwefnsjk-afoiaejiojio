//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

int check_bingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
    }
    if (count1 == BINGO_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][BINGO_SIZE - 1 - i]) {
            count2++;
        }
    }
    if (count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;

    // Fill the card with random numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = rand() % BINGO_NUMBERS + 1;
        }
    }

    // Print the card
    printf("Your bingo card:\n");
    print_card(&card);

    // Mark numbers on the card until bingo is achieved
    int numbers_drawn = 0;
    while (!check_bingo(&card)) {
        // Draw a random number
        int number = rand() % BINGO_NUMBERS + 1;

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    card.marked[i][j] = 1;
                }
            }
        }

        // Increment the number of numbers drawn
        numbers_drawn++;
    }

    // Print the number of numbers drawn
    printf("Bingo! You won in %d numbers drawn.\n", numbers_drawn);

    return 0;
}