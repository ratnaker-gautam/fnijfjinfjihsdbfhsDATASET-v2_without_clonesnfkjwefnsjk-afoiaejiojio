//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4 // 4x4 Grid
#define CARD_COUNT (SIZE * SIZE)

// Function to initialize the cards
void initCards(int cards[]) {
    for (int i = 0; i < CARD_COUNT; i += 2) {
        cards[i] = cards[i + 1] = i / 2 + 1; // Assign pairs
    }
    // Shuffle the cards
    for (int i = CARD_COUNT - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

// Function to display the game board
void displayBoard(int cards[], int revealed[]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i * SIZE + j])
                printf("%2d ", cards[i * SIZE + j]);
            else
                printf(" * "); // Placeholder for unrevealed cards
        }
        printf("\n");
    }
}

// Function to check for a match
int checkMatch(int cards[], int revealed[], int first, int second) {
    return cards[first] == cards[second];
}

// Main memory game functionality
int main() {
    int cards[CARD_COUNT];
    int revealed[CARD_COUNT] = {0}; // All cards are hidden initially
    int pairCount = 0;

    srand(time(NULL)); // Seed for randomness
    initCards(cards); // Initialize and shuffle cards

    while (pairCount < CARD_COUNT / 2) {
        displayBoard(cards, revealed);
        int firstChoice, secondChoice;

        // Get the first card choice
        printf("Select the first card (0 to %d): ", CARD_COUNT - 1);
        scanf("%d", &firstChoice);
        revealed[firstChoice] = 1; // Reveal the card
        displayBoard(cards, revealed);

        // Get the second card choice
        printf("Select the second card: ");
        scanf("%d", &secondChoice);
        revealed[secondChoice] = 1; // Reveal the second card
        displayBoard(cards, revealed);

        // Check for match
        if (checkMatch(cards, revealed, firstChoice, secondChoice)) {
            printf("Match found!\n");
            pairCount++;
        } else {
            printf("Not a match. Try again!\n");
            revealed[firstChoice] = 0; // Hide the first card
            revealed[secondChoice] = 0; // Hide the second card
        }
    }

    printf("Congratulations! You've matched all pairs!\n");
    return 0;
}