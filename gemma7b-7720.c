//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card Structure
typedef struct BingoCard {
    int numbers[5][5];
    int cards[10];
    int winningNumbers[5];
} BingoCard;

// Function to Generate Bingo Card
void generateBingoCard(BingoCard *card) {
    // Shuffle the numbers
    srand(time(NULL));
    for (int i = 0; i < 25; i++) {
        card->numbers[rand() % 5][rand() % 5] = 1;
    }

    // Mark the winning numbers
    card->winningNumbers[0] = 1;
    card->winningNumbers[1] = 2;
    card->winningNumbers[2] = 3;
    card->winningNumbers[3] = 4;
    card->winningNumbers[4] = 5;
}

// Function to Check if a Card Won
int checkBingoCard(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        if (card->winningNumbers[i] == card->numbers[rand() % 5][rand() % 5]) {
            return 1;
        }
    }

    return 0;
}

int main() {
    // Create an array of bingo cards
    BingoCard cards[10];

    // Generate the bingo cards
    for (int i = 0; i < 10; i++) {
        generateBingoCard(&cards[i]);
    }

    // Draw the numbers
    for (int i = 0; i < 10; i++) {
        if (checkBingoCard(&cards[i])) {
            printf("Bingo! Card %d won!\n", cards[i].cards[i]);
        }
    }

    return 0;
}