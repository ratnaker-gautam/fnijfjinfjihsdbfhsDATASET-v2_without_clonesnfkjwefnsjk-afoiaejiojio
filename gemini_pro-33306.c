//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void print_card(BingoCard card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

int check_bingo(BingoCard card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card.marked[i][j]) {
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
            if (card.marked[j][i]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card.marked[i][i]) {
            count1++;
        }
        if (card.marked[i][BINGO_SIZE - i - 1]) {
            count2++;
        }
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;

    // Fill the card with random numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = rand() % 75 + 1;
        }
    }

    // Print the card
   /* printf("Your bingo card:\n");
    print_card(card);*/

    // Start the game
    int number;
    while (1) {
        // Get a random number
        number = rand() % 75 + 1;

        // Mark the number on the card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    card.marked[i][j] = 1;
                }
            }
        }

        // Print the card
        /*printf("\nYour card after marking %d:\n", number);
        print_card(card);*/

        // Check for bingo
        if (check_bingo(card)) {
            printf("BINGO! You won!\n");
            break;
        }
    }

    return 0;
}