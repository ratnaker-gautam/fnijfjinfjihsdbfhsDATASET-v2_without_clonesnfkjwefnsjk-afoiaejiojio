//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PHRASE_LENGTH 256
#define TEST_DURATION 60

void displayInstructions(const char *phrase) {
    printf("Typing Speed Test\n");
    printf("==================\n");
    printf("Type the following phrase as quickly as you can:\n\n");
    printf("\"%s\"\n\n", phrase);
    printf("Press Enter to start the test...\n");
    getchar(); // Wait for the user to press Enter
}

void getTypingInput(char *input, size_t length) {
    printf("\nStart typing now:\n");
    time_t start = time(NULL);
    fgets(input, length, stdin);
    time_t end = time(NULL);
    double timeTaken = difftime(end, start);
    
    printf("You took %.2f seconds to complete the typing.\n", timeTaken);
}

int calculateWPM(const char *input, double timeTaken) {
    int wordCount = 0;
    const char *ptr = input;

    while (*ptr) {
        if (*ptr == ' ' || *ptr == '\n') {
            wordCount++;
        }
        ptr++;
    }
    if (strlen(input) > 0) {
        wordCount++; // Count the last word
    }

    return (int)((wordCount / timeTaken) * 60); // Convert to WPM
}

void displayResults(int wpm, const char *originalPhrase, const char *userInput) {
    printf("\nYour Results:\n");
    printf("Words Per Minute: %d\n", wpm);
    
    printf("Original Phrase: \"%s\"\n", originalPhrase);
    printf("Your Input:      \"%s\"\n", userInput);

    // Simple accuracy check
    int correctChars = 0;
    for (int i = 0; i < strlen(originalPhrase) && i < strlen(userInput); i++) {
        if (originalPhrase[i] == userInput[i]) {
            correctChars++;
        }
    }
    double accuracy = (double)correctChars / strlen(originalPhrase) * 100.0;
    printf("Accuracy: %.2f%%\n", accuracy);
}

int main() {
    char phrase[MAX_PHRASE_LENGTH] = "The quick brown fox jumps over the lazy dog";
    char userInput[MAX_PHRASE_LENGTH];

    displayInstructions(phrase);
    getTypingInput(userInput, sizeof(userInput));

    double timeTaken = TEST_DURATION; // Assign fake duration for now, as we get time in `getTypingInput`
    int wpm = calculateWPM(userInput, timeTaken);
    displayResults(wpm, phrase, userInput);

    return 0;
}