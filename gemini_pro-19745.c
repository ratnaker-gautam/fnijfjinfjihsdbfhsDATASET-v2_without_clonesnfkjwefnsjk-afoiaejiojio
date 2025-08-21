//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card data structure
struct Card {
    int value;
    int revealed;
};

// Game variables
#define NUM_CARDS 20
#define NUM_PAIRS 10
struct Card deck[NUM_CARDS];
int matchesFound = 0;

// Function prototypes
void setupGame();
void printBoard();
void checkPair(int card1, int card2);

int main() {
    setupGame();

    // Main game loop
    while (matchesFound < NUM_PAIRS) {
        printBoard();

        // Get user input
        int card1, card2;
        printf("Enter card 1 index: ");
        scanf("%d", &card1);
        printf("Enter card 2 index: ");
        scanf("%d", &card2);

        // Check if the cards are a pair
        checkPair(card1, card2);
    }

    printf("Congratulations! You found all the pairs!\n");

    return 0;
}

// Function definitions

// Sets up the game by generating a random deck of cards
void setupGame() {
    srand(time(NULL));

    // Generate a list of values for the cards
    int values[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        values[i] = i % NUM_PAIRS + 1;
    }

    // Shuffle the values
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Create the deck of cards
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].value = values[i];
        deck[i].revealed = 0;
    }
}

// Prints the game board
void printBoard() {
    printf("Memory Match Board:\n");
    for (int i = 0; i < NUM_CARDS; i++) {
        if (deck[i].revealed) {
            printf("%d ", deck[i].value);
        } else {
            printf("? ");
        }
    }
    printf("\n");
}

// Checks if the two given cards are a pair
void checkPair(int card1, int card2) {
    if (deck[card1].value == deck[card2].value) {
        deck[card1].revealed = 1;
        deck[card2].revealed = 1;
        matchesFound++;
        printf("You found a pair!\n");
    } else {
        printf("Not a match!\n");
    }
}