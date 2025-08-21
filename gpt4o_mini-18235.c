//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define TIME_LIMIT 60

void getRandomText(char *buffer, int length) {
    const char *texts[] = {
        "The quick brown fox jumps over the lazy dog.",
        "C is a powerful general-purpose programming language.",
        "Typing speed tests can help improve your writing efficiency.",
        "Practice makes perfect when it comes to keyboard skills.",
        "Open-source software is collaborative and community-driven."
    };
    int randomIndex = rand() % (sizeof(texts) / sizeof(texts[0]));
    strncpy(buffer, texts[randomIndex], length);
    buffer[length - 1] = '\0'; // Ensure null-termination
}

void displayInstructions(const char *text) {
    printf("Welcome to the Typing Speed Test!\n\n");
    printf("You have %d seconds to type the following text:\n\n", TIME_LIMIT);
    printf("\"%s\"\n\n", text);
    printf("Press Enter when you are ready to start...\n");
    getchar();
}

int measureTypingSpeed(const char *expectedText) {
    char userInput[MAX_TEXT_LENGTH];
    time_t startTime, endTime;

    printf("Start typing now...\n");
    startTime = time(NULL);

    // Get user input
    fgets(userInput, sizeof(userInput), stdin);
    endTime = time(NULL);

    // Trim newline character if present
    userInput[strcspn(userInput, "\n")] = 0;

    // Calculate time taken
    double timeTaken = difftime(endTime, startTime);
    if (timeTaken > TIME_LIMIT) {
        printf("Time limit exceeded! You have %d seconds to type.\n", TIME_LIMIT);
        return 0;
    }

    // Calculate typing speed
    int typedCharacters = strlen(userInput);
    double speed = (typedCharacters / timeTaken) * 60; // characters per minute

    // Compare input with expected text
    if (strcmp(userInput, expectedText) == 0) {
        printf("Perfect match! Your typing speed is %.2f characters per minute.\n", speed);
    } else {
        printf("You typed: \"%s\"\n", userInput);
        printf("Expected: \"%s\"\n", expectedText);
        printf("Your typing speed is %.2f characters per minute.\n", speed);
    }

    return 1;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char randomText[MAX_TEXT_LENGTH];
    getRandomText(randomText, sizeof(randomText));
    
    displayInstructions(randomText);
    
    measureTypingSpeed(randomText);

    printf("Thank you for participating in the typing speed test!\n");
    return 0;
}