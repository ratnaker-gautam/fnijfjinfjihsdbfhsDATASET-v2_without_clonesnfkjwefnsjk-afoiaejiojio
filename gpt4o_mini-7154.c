//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define TEXT_LENGTH 256
#define PROMPT_BUFFER_SIZE 80

// Function prototypes
void displayInstructions(const char *text);
void clearInputBuffer();
int compareStrings(const char *str1, const char *str2);
void getTypingInput(char *input, int max_length);
int countWords(const char *text);
int measureTypingSpeed(time_t startTime, time_t endTime, int totalTypedWords);

int main() {
    const char *textToType = "The quick brown fox jumps over the lazy dog.";
    char userInput[MAX_INPUT_LENGTH];
    time_t startTime, endTime;
    int totalTypedWords, errors;

    // Display instructions and text
    displayInstructions(textToType);

    // Start typing test
    printf("Press 'Enter' to start typing...\n");
    getchar();  // Wait for user to press enter

    startTime = time(NULL);  // Start timing
    getTypingInput(userInput, MAX_INPUT_LENGTH);  // Get user's input
    endTime = time(NULL);  // End timing

    // Calculate total words typed and errors
    totalTypedWords = countWords(userInput);
    errors = compareStrings(userInput, textToType);

    // Display results
    printf("Typing test completed.\n");
    printf("You typed: \"%s\"\n", userInput);
    printf("Errors made: %d\n", errors);
    printf("Total words typed: %d\n", totalTypedWords);
    
    // Calculate and display typing speed
    int typingSpeed = measureTypingSpeed(startTime, endTime, totalTypedWords);
    printf("Your typing speed: %d WPM\n", typingSpeed);

    return 0;
}

void displayInstructions(const char *text) {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be timed while you type the following text:\n");
    printf("\"%s\"\n", text);
    printf("Do not worry about making mistakes; we will count them for you.\n");
    printf("Ready? Let's begin!\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int compareStrings(const char *str1, const char *str2) {
    int errors = 0;
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    
    for (int i = 0; i < len1 || i < len2; i++) {
        if (str1[i] != str2[i]) {
            errors++;
        }
    }
    return errors;
}

void getTypingInput(char *input, int max_length) {
    printf("Start typing below:\n");
    
    // Clear input buffer just in case
    clearInputBuffer();

    // Get user's input
    if (fgets(input, max_length, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }
    }
}

int countWords(const char *text) {
    int count = 0;
    const char *p = text;
    
    while (*p) {
        while (*p && isspace(*p)) p++; // Skip spaces
        if (*p) count++; // Count the word
        while (*p && !isspace(*p)) p++; // Skip non-space characters
    }
    return count;
}

int measureTypingSpeed(time_t startTime, time_t endTime, int totalTypedWords) {
    double timeTaken = difftime(endTime, startTime); // time in seconds
    int minutes = timeTaken / 60; // Convert to minutes
    
    if (minutes == 0) {
        return totalTypedWords; // Assume 1 WPM if < 1 minute
    }
    
    return (totalTypedWords / minutes);
}