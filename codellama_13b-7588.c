//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAX_BINGO_CARDS 10
#define MAX_BINGO_NUMBERS 25

// Struct to store a Bingo card
typedef struct {
    int numbers[MAX_BINGO_NUMBERS];
} BingoCard;

// Function to print a Bingo card
void printCard(BingoCard *card) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        printf("%d ", card->numbers[i]);
    }
    printf("\n");
}

// Function to check if a number is on a Bingo card
int isNumberOnCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a player has Bingo
int hasPlayerBingo(BingoCard *cards, int player) {
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        if (isNumberOnCard(&cards[i], player)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    // Generate Bingo numbers
    int bingoNumbers[MAX_BINGO_NUMBERS];
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        bingoNumbers[i] = i + 1;
    }

    // Shuffle Bingo numbers
    srand(time(NULL));
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        int randIndex = rand() % MAX_BINGO_NUMBERS;
        int temp = bingoNumbers[i];
        bingoNumbers[i] = bingoNumbers[randIndex];
        bingoNumbers[randIndex] = temp;
    }

    // Create Bingo cards
    BingoCard cards[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
            cards[i].numbers[j] = bingoNumbers[j];
        }
    }

    // Shuffle Bingo cards
    for (int i = 0; i < MAX_PLAYERS; i++) {
        for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
            int randIndex = rand() % MAX_BINGO_NUMBERS;
            int temp = cards[i].numbers[j];
            cards[i].numbers[j] = cards[i].numbers[randIndex];
            cards[i].numbers[randIndex] = temp;
        }
    }

    // Print Bingo cards
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printCard(&cards[i]);
    }

    // Draw numbers and check for Bingo
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        int number = bingoNumbers[i];
        for (int j = 0; j < MAX_PLAYERS; j++) {
            if (isNumberOnCard(&cards[j], number)) {
                printf("Player %d has Bingo with number %d!\n", j + 1, number);
            }
        }
    }

    return 0;
}