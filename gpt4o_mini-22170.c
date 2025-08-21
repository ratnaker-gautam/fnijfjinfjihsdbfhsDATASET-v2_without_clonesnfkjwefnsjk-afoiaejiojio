//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LEN 256
#define BUFFER_SIZE 64

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void displayInstructions() {
    printf("\n============================\n");
    printf("Typing Speed Test\n");
    printf("============================\n");
    printf("Type the following sentence as quickly as possible:\n\n");
}

void loadTestText(char *text) {
    // Example sentence for typing test
    strcpy(text, "The quick brown fox jumps over the lazy dog.");
}

double calculateTimeElapsed(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main() {
    char testText[MAX_LEN];
    char userInput[MAX_LEN];
    struct timespec startTime, endTime;
    double elapsedTime;

    // Load test text
    loadTestText(testText);

    // Clear the screen and display instructions
    clearScreen();
    displayInstructions();
    
    // Display the test text
    printf("%s\n\n", testText);
    printf("Press Enter when you're ready to start...\n");
    getchar();  // Wait for user to press Enter

    // Start timing
    clock_gettime(CLOCK_MONOTONIC, &startTime);
    
    printf("\nStart typing: ");
    fgets(userInput, MAX_LEN, stdin); // Get user input

    // End timing
    clock_gettime(CLOCK_MONOTONIC, &endTime);
    elapsedTime = calculateTimeElapsed(startTime, endTime);

    // Calculate WPM (words per minute)
    int wordsCount = 0;
    char *token = strtok(userInput, " \n");
    while (token != NULL) {
        wordsCount++;
        token = strtok(NULL, " \n");
    }

    // Calculate typing speed
    double wpm = (wordsCount / elapsedTime) * 60;

    // Display results
    clearScreen();
    printf("============================\n");
    printf("Your Results\n");
    printf("============================\n");
    printf("Time: %.2f seconds\n", elapsedTime);
    printf("Typed words: %d\n", wordsCount);
    printf("Typing speed: %.2f WPM\n", wpm);
    
    // Compare with test text for accuracy
    int correctChars = 0;
    for (int i = 0; i < strlen(testText); i++) {
        if (userInput[i] == testText[i]) {
            correctChars++;
        }
    }
    
    // Calculate accuracy
    double accuracy = ((double)correctChars / strlen(testText)) * 100;
    
    printf("Accuracy: %.2f%%\n", accuracy);
    printf("============================\n\n");

    return 0;
}