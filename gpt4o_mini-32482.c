//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

typedef struct {
    char theory[MAX_LENGTH];
    int loveFactor;
} ConspiracyTheory;

void generateTheories(ConspiracyTheory theories[MAX_THEORIES]);
void printRandomConspiracyTheory(ConspiracyTheory theories[MAX_THEORIES]);

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    srand(time(NULL));

    // Generate conspiracy theories themed around love, fate, and secrecy
    generateTheories(theories);
    printRandomConspiracyTheory(theories);

    return 0;
}

void generateTheories(ConspiracyTheory theories[MAX_THEORIES]) {
    // First half of the conspiracy theories
    strcpy(theories[0].theory, "In fair Verona, the Capulet feud was orchestrated by time travelers wishing to alter the fate of love.");
    theories[0].loveFactor = 10;

    strcpy(theories[1].theory, "Beneath the masquerade, Romeo was actually a spy sent by the Montague family to infiltrate the Capulets.");
    theories[1].loveFactor = 8;

    strcpy(theories[2].theory, "Juliet’s potion was a government experiment to control the lovesick youth of Verona.");
    theories[2].loveFactor = 9;

    strcpy(theories[3].theory, "The Nurse, known for her comedic distractions, was a double agent for a secret society aimed at thwarting true love.");
    theories[3].loveFactor = 7;

    strcpy(theories[4].theory, "The balcony scene is an ancient ritual that opens a portal to another dimension where love is free from societal bounds.");
    theories[4].loveFactor = 9;

    // Second half of the conspiracy theories
    strcpy(theories[5].theory, "Verona's peace was perpetuated by the Montague family to keep the Capulet inheritance under wraps.");
    theories[5].loveFactor = 8;

    strcpy(theories[6].theory, "The letter that sealed Romeo and Juliet’s fate contained codes revealing a greater conspiracy involving the nobility of Italy.");
    theories[6].loveFactor = 10;

    strcpy(theories[7].theory, "As the stars aligned during their meeting, an astrological event was predicted that could dictate the rule of love in the realm.");
    theories[7].loveFactor = 9;

    strcpy(theories[8].theory, "The tomb where Juliet lies is said to contain secrets of an ancient civilization that had once revered love as a deity.");
    theories[8].loveFactor = 7;

    strcpy(theories[9].theory, "Romeo’s banishment was the result of a greater pact among the rival families of Verona—keeping love hidden to maintain power.");
    theories[9].loveFactor = 8;
}

// Function to print out a random conspiracy theory based on love factor
void printRandomConspiracyTheory(ConspiracyTheory theories[MAX_THEORIES]) {
    int randomIndex = rand() % MAX_THEORIES;

    printf("Behold, the dark secret of love revealed:\n");
    printf("\"%s\"\n", theories[randomIndex].theory);
    printf("Love factor: %d/10\n", theories[randomIndex].loveFactor);

    // Illustrate the melancholic fate of Romeo and Juliet
    if (theories[randomIndex].loveFactor > 8) {
        printf("\nAlas, high love can lead to great peril. Such is the way of the star-crossed lovers!\n");
    } else {
        printf("\n'Tis but a flicker in the candle of fate, for love is sometimes fleeting.\n");
    }
}