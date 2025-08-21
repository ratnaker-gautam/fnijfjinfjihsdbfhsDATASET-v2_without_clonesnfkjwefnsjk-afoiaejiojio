//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define SIZE 4
#define TOTAL_CARDS (SIZE * SIZE)

char cards[TOTAL_CARDS];
char shown[TOTAL_CARDS];

void initializeCards() {
    for (int i = 0; i < TOTAL_CARDS / 2; i++) {
        cards[i] = 'A' + i; // Assign letters A, B, C, ...
        cards[i + (TOTAL_CARDS / 2)] = 'A' + i; // Duplicate each letter
    }

    // Shuffle cards
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int r = rand() % TOTAL_CARDS;
        char temp = cards[i];
        cards[i] = cards[r];
        cards[r] = temp;
    }

    memset(shown, 0, sizeof(shown)); // Reset shown cards
}

void displayBoard() {
    printf("\nMemory Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            if (shown[index]) {
                printf("%c ", cards[index]);
            } else {
                printf("* "); // Hidden card
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isGameWon() {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        if (!shown[i]) {
            return 0; // Game not yet won
        }
    }
    return 1; // All cards matched!
}

void getInput(int *first, int *second) {
    printf("Select two cards (0 to %d): ", TOTAL_CARDS - 1);
    scanf("%d %d", first, second);

    // Validate input
    while ((*first < 0 || *first >= TOTAL_CARDS || shown[*first]) ||
           (*second < 0 || *second >= TOTAL_CARDS || shown[*second]) ||
           (*first == *second)) {
        printf("Invalid input! Please try again: ");
        scanf("%d %d", first, second);
    }
}

int main() {
    srand(time(NULL));
    initializeCards();
    
    printf("Welcome to the Memory Game!\n");
    printf("Can you remember where the pairs are hidden? Let’s find out!\n");

    while (!isGameWon()) {
        displayBoard();

        int first, second;
        getInput(&first, &second);

        shown[first] = 1; // Show first selected card
        shown[second] = 1; // Show second selected card

        displayBoard();

        // Check for a match
        if (cards[first] != cards[second]) {
            printf("No match! Try again.\n");
            shown[first] = 0; // Hide first selected card again
            shown[second] = 0; // Hide second selected card again
        } else {
            printf("It's a match! Cards: %c and %c\n", cards[first], cards[second]);
        }
    }

    printf("Congratulations! You've found all the pairs!\n");
    return 0;
}