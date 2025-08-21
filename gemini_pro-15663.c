//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: portable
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
            count += card->marked[i][j];
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            count += card->marked[j][i];
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0, count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        count1 += card->marked[i][i];
        count2 += card->marked[i][BINGO_SIZE - 1 - i];
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create bingo card
    BingoCard card;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = (rand() % BINGO_NUMBERS) + 1;
            card.marked[i][j] = 0;
        }
    }

    // Print bingo card
    printf("Your bingo card:\n");
    print_card(&card);

    // Draw numbers
    int drawn_numbers[BINGO_NUMBERS];
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        drawn_numbers[i] = 0;
    }

    int number;
    while (1) {
        // Draw a random number
        number = (rand() % BINGO_NUMBERS) + 1;

        // Check if the number has already been drawn
        if (drawn_numbers[number - 1] == 1) {
            continue;
        }

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    card.marked[i][j] = 1;
                }
            }
        }

        // Check if the card has bingo
        if (check_bingo(&card)) {
            printf("Bingo! You won!\n");
            break;
        }

        // Print the drawn number
        printf("Drawn number: %d\n", number);

        // Mark the number as drawn
        drawn_numbers[number - 1] = 1;
    }

    return 0;
}