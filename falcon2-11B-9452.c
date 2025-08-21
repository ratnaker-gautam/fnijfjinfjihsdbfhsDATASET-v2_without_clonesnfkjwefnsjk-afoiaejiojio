//Falcon2-11B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int numTheories = 5; // Number of conspiracy theories to generate
int numWords = 10; // Number of words per conspiracy theory

// Function prototypes
void generateTheories();
void generateWord(int wordNum, int wordLen);

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Generate conspiracy theories
    generateTheories();
    
    // Print conspiracy theories
    printf("Random Conspiracy Theories:\n");
    for (int i = 0; i < numTheories; i++) {
        printf("Theory %d:\n", i+1);
        printf("  ");
        for (int j = 0; j < numWords; j++) {
            generateWord(j, rand() % numWords);
        }
        printf("\n");
    }
    
    return 0;
}

// Function to generate conspiracy theories
void generateTheories() {
    printf("Generating conspiracy theories...\n");
    for (int i = 0; i < numTheories; i++) {
        printf("Theory %d:\n", i+1);
        printf("  ");
        for (int j = 0; j < numWords; j++) {
            generateWord(j, rand() % numWords);
        }
        printf("\n");
    }
}

// Function to generate a word with random length
void generateWord(int wordNum, int wordLen) {
    int numChars = rand() % (wordLen + 1); // Random number of characters in word
    char word[numChars];
    
    for (int i = 0; i < numChars; i++) {
        word[i] = 'a' + rand() % 26; // Random character from A to Z
    }
    
    printf("%d. %s\n", wordNum, word);
}