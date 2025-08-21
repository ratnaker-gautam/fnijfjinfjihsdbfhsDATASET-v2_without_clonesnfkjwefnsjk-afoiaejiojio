//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", card->numbers[i][j]);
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
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[j][i]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0, count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
        if (card->marked[i][BINGO_SIZE - i - 1]) {
            count2++;
        }
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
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
            card.numbers[i][j] = (rand() % 90) + 1;
        }
    }

    // Print the card
    printf("Bingo Card:\n");
    print_card(&card);

    // Play the game
    int number;
    while (1) {
        // Generate a random number
        number = (rand() % 90) + 1;

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    card.marked[i][j] = 1;
                }
            }
        }

        // Check for bingo
        if (check_bingo(&card)) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}