//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Global variables
int nCards = 16;
int cardCount[16];
int currentCard = 0;
int cardIndex;
int lastCard = 0;
bool gameOver = false;

// Function prototypes
void shuffle();
void printCard(int card);
int getCard(int index);
void revealCard(int card);
void checkWin();

// Main function
int main(int argc, char *argv[]) {
    // Initialize card count and current card index
    for (int i = 0; i < 16; i++) {
        cardCount[i] = 0;
    }
    cardIndex = 0;
    currentCard = 0;
    lastCard = 0;
    gameOver = false;

    // Shuffle the cards
    shuffle();

    // Play the game
    while (!gameOver) {
        printCard(currentCard);
        revealCard(currentCard);
        if (currentCard!= lastCard) {
            cardIndex++;
            lastCard = currentCard;
            currentCard = getCard(cardIndex);
            printf("You guessed correctly!\n");
            printf("Total cards guessed correctly: %d\n", cardCount[currentCard]);
        } else {
            printf("You guessed incorrectly!\n");
            printf("Total cards guessed correctly: %d\n", cardCount[currentCard]);
            gameOver = true;
        }
    }
    checkWin();
    return 0;
}

// Shuffle function
void shuffle() {
    int r;
    srand(time(0));
    for (int i = 0; i < nCards; i++) {
        r = rand() % nCards;
        int temp = cardCount[r];
        cardCount[r] = cardCount[i];
        cardCount[i] = temp;
    }
}

// Print card function
void printCard(int card) {
    printf("Card %d: ", card);
    for (int i = 0; i < 4; i++) {
        printf("%d ", getCard(card));
    }
    printf("\n");
}

// Get card function
int getCard(int index) {
    if (index < 0 || index >= nCards) {
        printf("Invalid index\n");
        exit(1);
    }
    return cardCount[index];
}

// Reveal card function
void revealCard(int card) {
    cardCount[card]++;
}

// Check win function
void checkWin() {
    for (int i = 0; i < nCards; i++) {
        if (cardCount[i] == 16) {
            printf("Congratulations! You win the game!\n");
            break;
        }
    }
}