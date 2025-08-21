//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define TEXT_SIZE 512
#define PROMPT_LENGTH 100
#define WORD_COUNT 10

const char *sampleText[] = {
    "The quick brown fox jumps over the lazy dog.",
    "To be or not to be, that is the question.",
    "A journey of a thousand miles begins with a single step.",
    "All that glitters is not gold.",
    "In the middle of difficulty lies opportunity.",
    "The only thing we have to fear is fear itself.",
    "To infinity and beyond!",
    "The mind is everything. What you think you become.",
    "Life is what happens when you're busy making other plans.",
    "You must be the change you wish to see in the world."
};

void clearBuffer() {
    while (getchar() != '\n');
}

void selectRandomText(char *buffer) {
    int randomIndex = rand() % (sizeof(sampleText) / sizeof(sampleText[0]));
    strncpy(buffer, sampleText[randomIndex], TEXT_SIZE);
}

void startTypingTest() {
    char inputText[TEXT_SIZE];
    char displayedText[TEXT_SIZE];
    clock_t startTime, endTime;
    double timeTaken;

    // Seed for random number generation
    srand(time(NULL));

    // Select random text
    selectRandomText(displayedText);
    printf("Typing Speed Test\n");
    printf("Type the following text as fast as you can:\n");
    printf("\"%s\"\n", displayedText);
    printf("Press [Enter] to start...\n");
    clearBuffer();  // Clear buffer to wait for user to press Enter

    // Start timer
    startTime = clock();

    // Get user input
    fgets(inputText, TEXT_SIZE, stdin);

    // End timer
    endTime = clock();

    // Calculate time taken in seconds
    timeTaken = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    // Evaluate results
    int wordCount = 0;
    char *token = strtok(displayedText, " ");
    while (token != NULL) {
        wordCount++;
        token = strtok(NULL, " ");
    }

    if (strncmp(inputText, displayedText, strlen(displayedText)) == 0) {
        int wpm = (wordCount * 60) / timeTaken; // Words per minute calculation
        printf("Congratulations! You typed the text correctly.\n");
        printf("Your typing speed: %d WPM\n", wpm);
    } else {
        printf("Try again! Your input did not match the displayed text.\n");
    }
}

int main() {
    while (1) {
        startTypingTest();
        printf("\nDo you want to try again? (y/n): ");
        char choice = getchar();
        clearBuffer();  // Clear buffer before next decision
        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
    printf("Thank you for participating!\n");
    return 0;
}