//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_SIZE 256

void initializeFrequency(int frequency[]) {
    for (int i = 0; i < ASCII_SIZE; i++) {
        frequency[i] = 0;
    }
}

void calculateFrequency(const char *text, int frequency[]) {
    while (*text) {
        frequency[(unsigned char)*text]++;
        text++;
    }
}

void sortFrequency(int frequency[], char characters[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (frequency[i] < frequency[j]) {
                // Swap frequency
                int tempFreq = frequency[i];
                frequency[i] = frequency[j];
                frequency[j] = tempFreq;

                // Swap characters
                char tempChar = characters[i];
                characters[i] = characters[j];
                characters[j] = tempChar;
            }
        }
    }
}

void displayResults(const char characters[], const int frequency[], int size) {
    printf("Character Frequency Analysis:\n");
    printf("%-15sFrequency\n", "Character");
    printf("------------------------\n");
    
    for (int i = 0; i < size; i++) {
        if (frequency[i] > 0) {
            printf("%-15c%d\n", characters[i], frequency[i]);
        }
    }
}

int main() {
    char text[1024];
    int frequency[ASCII_SIZE];
    char characters[ASCII_SIZE];
    int uniqueCharCount = 0;

    // Initialize frequency array
    initializeFrequency(frequency);
    
    // Input text from user
    printf("Enter text (max 1024 characters):\n");
    fgets(text, sizeof(text), stdin);
    
    // Calculate frequency of each character
    calculateFrequency(text, frequency);
    
    // Collect unique characters
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (frequency[i] > 0) {
            characters[uniqueCharCount] = (char)i;
            uniqueCharCount++;
        }
    }
    
    // Sort the frequencies in descending order
    sortFrequency(frequency, characters, uniqueCharCount);
    
    // Display the results
    displayResults(characters, frequency, uniqueCharCount);
    
    return 0;
}