//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int called_numbers[BINGO_SIZE*BINGO_SIZE];
    int called_count;
} BingoCard;

void print_card(BingoCard* card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

int check_win(BingoCard* card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[i][j] == -1) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[j][i] == -1) {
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
        if (card->numbers[i][i] == -1) {
            count1++;
        }
    }
    if (count1 == BINGO_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->numbers[i][BINGO_SIZE - i - 1] == -1) {
            count2++;
        }
    }
    if (count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a new bingo card
    BingoCard card;

    // Fill the card with random numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = rand() % 100 + 1;
        }
    }

    // Print the card
    printf("Your bingo card:\n");
    print_card(&card);

    // Play the game
    while (!check_win(&card)) {
        // Get a random number
        int number = rand() % 100 + 1;

        // Check if the number has already been called
        int found = 0;
        for (int i = 0; i < card.called_count; i++) {
            if (card.called_numbers[i] == number) {
                found = 1;
                break;
            }
        }

        // If the number has not been called, mark it on the card
        if (!found) {
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (card.numbers[i][j] == number) {
                        card.numbers[i][j] = -1;
                        card.called_numbers[card.called_count++] = number;
                        break;
                    }
                }
            }

            // Print the card
            printf("Called number: %d\n", number);
            print_card(&card);
        }
    }

    // Print a winning message
    printf("Congratulations! You won!\n");

    return 0;
}