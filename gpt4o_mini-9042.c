//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int number;
    int marked;
} BingoCell;

typedef struct {
    BingoCell cells[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *card) {
    int num;
    int used[76] = {0}; // 1-75 are valid bingo numbers, index 0 unused

    srand(time(NULL));
    
    for (int i = 0; i < BINGO_SIZE; ++i) {
        for (int j = 0; j < BINGO_SIZE; ++j) {
            do {
                num = (rand() % 75) + 1; // Generates a random number between 1 and 75
            } while (used[num]); // Ensure the number isn't already used
            
            used[num] = 1; // Mark this number as used
            card->cells[i][j].number = num; // Assign the number to the Bingo cell
            card->cells[i][j].marked = 0; // Initially, no cells are marked
        }
    }
    card->cells[2][2].number = 0; // Free space in the center
    card->cells[2][2].marked = 1; // Mark the free space
}

void printCard(BingoCard *card) {
    printf("\nYour Bingo Card:\n");
    for (int i = 0; i < BINGO_SIZE; ++i) {
        for (int j = 0; j < BINGO_SIZE; ++j) {
            if (card->cells[i][j].marked) {
                printf("[X] "); // Show marked numbers with X
            } else {
                printf("[%2d] ", card->cells[i][j].number); // Print the number nicely padded
            }
        }
        printf("\n");
    }
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; ++i) {
        for (int j = 0; j < BINGO_SIZE; ++j) {
            if (card->cells[i][j].number == number) {
                card->cells[i][j].marked = 1; // Mark the number if it matches
            }
        }
    }
}

int checkBingo(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; ++i) {
        int rowMarked = 1, colMarked = 1;
        for (int j = 0; j < BINGO_SIZE; ++j) {
            if (!card->cells[i][j].marked) rowMarked = 0; // Check row
            if (!card->cells[j][i].marked) colMarked = 0; // Check column
        }
        if (rowMarked || colMarked)
            return 1; // Bingo found
    }

    // Check diagonals
    int diag1 = 1, diag2 = 1;
    for (int i = 0; i < BINGO_SIZE; ++i) {
        if (!card->cells[i][i].marked) diag1 = 0; // Check primary diagonal
        if (!card->cells[i][BINGO_SIZE - i - 1].marked) diag2 = 0; // Check secondary diagonal
    }
    return diag1 || diag2; // Return true if either diagonal is marked
}

int main() {
    BingoCard card;
    int number;

    initializeCard(&card);
    printCard(&card);

    printf("\nWelcome to the Bingo Simulator!\n");
    printf("Numbers will be drawn randomly from 1 to 75.\n");
    
    while (1) {
        printf("Enter a number to draw (1-75) or -1 to quit: ");
        scanf("%d", &number);

        if (number == -1) {
            printf("Thanks for playing!\n");
            break;
        }

        if (number < 1 || number > 75) {
            printf("Invalid number! Please select between 1 and 75.\n");
            continue;
        }

        markNumber(&card, number);
        printCard(&card);

        if (checkBingo(&card)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }
    return 0;
}