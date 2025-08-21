//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // Size of the memory card grid (SIZE x SIZE)
#define TOTAL_PAIRS (SIZE * SIZE) / 2

// Function to shuffle the cards
void shuffle(int cards[SIZE][SIZE]) {
    int temp[TOTAL_PAIRS * 2];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        temp[i] = i + 1;
        temp[i + TOTAL_PAIRS] = i + 1; // Repeat pairs
    }

    // Shuffle the array
    for (int i = 0; i < TOTAL_PAIRS * 2; i++) {
        int j = rand() % (TOTAL_PAIRS * 2);
        int tmp = temp[i];
        temp[i] = temp[j];
        temp[j] = tmp;
    }

    // Fill the grid with shuffled pairs
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cards[i][j] = temp[i * SIZE + j];
        }
    }
}

// Function to display the current state of the cards
void displayCards(int cards[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("\nHere's the current board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf(" %d ", cards[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

// Main function for the game
int main() {
    int cards[SIZE][SIZE];
    bool revealed[SIZE][SIZE] = { false };
    int firstPickRow, firstPickCol, secondPickRow, secondPickCol;
    int pairsFound = 0;

    srand(time(NULL)); // Seed the random number generator
    shuffle(cards);

    printf("🎉 Welcome to the C Memory Game! 🎉\n");
    printf("Try to match the pairs of cards!\n");

    while (pairsFound < TOTAL_PAIRS) {
        displayCards(cards, revealed);

        // First pick
        printf("Pick your first card! (row, col): ");
        scanf("%d %d", &firstPickRow, &firstPickCol);
        if (revealed[firstPickRow][firstPickCol]) {
            printf("Oops! That card is already revealed! Try again!\n");
            continue;
        }

        revealed[firstPickRow][firstPickCol] = true;
        displayCards(cards, revealed);

        // Second pick
        printf("Now pick your second card! (row, col): ");
        scanf("%d %d", &secondPickRow, &secondPickCol);
        if (revealed[secondPickRow][secondPickCol] || 
            (firstPickRow == secondPickRow && firstPickCol == secondPickCol)) {
            printf("Oops! That card is already revealed or it's the same! Try again!\n");
            revealed[firstPickRow][firstPickCol] = false; // Un-reveal the first pick
            continue;
        }

        revealed[secondPickRow][secondPickCol] = true;
        displayCards(cards, revealed);

        // Check if the cards match
        if (cards[firstPickRow][firstPickCol] == cards[secondPickRow][secondPickCol]) {
            printf("🎉 Hooray! You found a pair! 🎉\n");
            pairsFound++;
        } else {
            printf("😢 Sorry, those cards do not match! 😢\n");
            revealed[firstPickRow][firstPickCol] = false; // Un-reveal first card
            revealed[secondPickRow][secondPickCol] = false; // Un-reveal second card
        }
    }

    printf("🌈 Congratulations! You've matched all pairs! 🌈\n");
    return 0;
}