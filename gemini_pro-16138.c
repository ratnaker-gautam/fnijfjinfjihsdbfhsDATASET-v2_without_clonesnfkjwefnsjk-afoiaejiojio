//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: post-apocalyptic
// Amidst the desolate ruins, a lone survivor seeks solace...

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAD_SYMBOLS 26 // Letters in the nuclear alphabet
#define MAX_WORD_SIZE 50 // Maximum word size (excluding terminators)

// Global variables to represent the post-apocalyptic wasteland
char *wasteland = NULL;
int wastelandSize = 0;

// Function to initialize the post-apocalyptic wasteland
void initWasteland() {
    // Allocate memory for the wasteland
    wasteland = (char *)malloc(sizeof(char) * RAD_SYMBOLS);
    if (wasteland == NULL) {
        puts("Memory allocation failed. The wasteland remains empty.");
        exit(1);
    }
    
    // Initialize the wasteland with radioactive symbols
    for (int i = 0; i < RAD_SYMBOLS; i++) {
        wasteland[i] = 97 + i; // Using ASCII values of lowercase letters as symbols
    }
    wastelandSize = RAD_SYMBOLS;
}

// Function to check if a word is a palindrome
int isPalindrome(char *word) {
    int i = 0;
    int j = strlen(word) - 1;
    
    while (i < j) {
        if (word[i] != word[j]) {
            return 0; // Not a palindrome
        }
        i++;
        j--;
    }
    return 1; // Palindrome
}

// Function to generate a random word from the wasteland
char *generateRandomWord() {
    int wordSize = rand() % MAX_WORD_SIZE + 1;
    char *word = (char *)malloc(sizeof(char) * wordSize);
    if (word == NULL) {
        puts("Memory allocation failed. No words to scavenge.");
        exit(1);
    }
    
    for (int i = 0; i < wordSize; i++) {
        int index = rand() % wastelandSize;
        word[i] = wasteland[index];
    }
    word[wordSize] = '\0';
    return word;
}

// Function to handle the survivor's interactions with the wasteland
void survivorInteraction() {
    while (1) {
        puts("Enter a word (or type 'exit' to leave the wasteland):");
        char input[MAX_WORD_SIZE + 1];
        scanf("%s", input);
        
        if (strcmp(input, "exit") == 0) {
            puts("Farewell, survivor.");
            break;
        }
        
        char *word = generateRandomWord();
        puts("The wasteland whispers...");
        printf("%s\n", word);
        
        if (isPalindrome(word)) {
            puts("...a palindrome echoes through the ruins.");
        } else {
            puts("...silence consumes the broken letters.");
        }
        free(word);
    }
}

int main() {
    // Initialize the post-apocalyptic wasteland
    initWasteland();
    
    // The survivor enters the desolate wasteland
    survivorInteraction();
    
    // Free up the wasteland's resources
    free(wasteland);
    return 0;
}