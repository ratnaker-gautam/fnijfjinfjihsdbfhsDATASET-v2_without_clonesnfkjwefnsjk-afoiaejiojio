//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Bingo card data type
typedef struct {
    int numbers[ROWS][COLS];
    int marked[ROWS][COLS];
} BingoCard;

// Function to initialize a bingo card
void initBingoCard(BingoCard *card) {
    // Seed random number generator
    srand(time(NULL));

    // Generate unique random numbers for each cell
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int num;
            do {
                num = rand() % 75 + 1;
            } while (card->numbers[i][j] == num);
            card->numbers[i][j] = num;
        }
    }

    // Initialize marked cells to false
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card->marked[i][j] = 0;
        }
    }
}

// Function to print a bingo card
void printBingoCard(BingoCard *card) {
    printf("   B  I  N  G  O\n");
    printf("-------------------\n");
    for (int i = 0; i < ROWS; i++) {
        printf("| ");
        for (int j = 0; j < COLS; j++) {
            if (card->marked[i][j]) {
                printf("%2d*", card->numbers[i][j]);
            } else {
                printf("%2d  ", card->numbers[i][j]);
            }
        }
        printf(" |\n");
    }
    printf("-------------------\n");
}

// Function to check if a bingo card has won
int checkBingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < ROWS; i++) {
        int count = 0;
        for (int j = 0; j < COLS; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == COLS) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < COLS; j++) {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
    }
    if (count1 == ROWS) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card->marked[i][ROWS - i - 1]) {
            count2++;
        }
    }
    if (count2 == ROWS) {
        return 1;
    }

    return 0;
}

// Function to play a round of bingo
void playBingo(BingoCard *card, int number) {
    // Mark the number on the card if it exists
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Main function
int main() {
    // Create a bingo card
    BingoCard card;
    initBingoCard(&card);

    // Print the bingo card
    printBingoCard(&card);

    // Play the game until someone wins
    int number;
    do {
        // Get a random number
        number = rand() % 75 + 1;

        // Play the round
        playBingo(&card, number);

        // Print the bingo card
        printBingoCard(&card);

        // Check if someone has won
    } while (!checkBingo(&card));

    // Congratulate the winner
    printf("BINGO! You win!\n");

    return 0;
}