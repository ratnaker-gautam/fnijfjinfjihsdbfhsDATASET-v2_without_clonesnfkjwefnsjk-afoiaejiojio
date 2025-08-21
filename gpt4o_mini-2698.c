//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define PROMPT_LENGTH 100
#define TIME_LIMIT 30 // Time limit for typing in seconds

void clearScreen() {
    // Clear the terminal screen for better visibility
    printf("\033[H\033[J");
}

void displayInstructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type the following prompt as accurately as possible.\n", TIME_LIMIT);
    printf("Press [Enter] to begin...\n");
    getchar();
    clearScreen();
}

void generatePrompt(char *prompt) {
    // Predefined text for typing test
    const char *textOptions[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "In the middle of difficulty lies opportunity.",
        "Life is 10% what happens to us and 90% how we react to it."
    };

    int n = sizeof(textOptions) / sizeof(textOptions[0]);
    strcpy(prompt, textOptions[rand() % n]);
}

int calculateAccuracy(const char *input, const char *prompt) {
    int correctChars = 0;
    int totalChars = strlen(prompt);

    for (int i = 0; i < totalChars; i++) {
        if (input[i] == prompt[i]) {
            correctChars++;
        }
    }
    return (int)((correctChars / (float)totalChars) * 100);
}

void startTypingTest(char *prompt) {
    char userInput[MAX_TEXT_LENGTH];
    time_t startTime, currentTime;

    printf("Type the following prompt:\n");
    printf("\"%s\"\n\n", prompt);
    
    startTime = time(NULL);
    
    // Get the user input
    printf("Start Typing:\n");
    printf("> ");
    fgets(userInput, MAX_TEXT_LENGTH, stdin);
    
    // Get the current time after input
    currentTime = time(NULL);
    
    // Check the time taken
    double secondsTaken = difftime(currentTime, startTime);
    
    if (secondsTaken > TIME_LIMIT) {
        printf("Time's up! You exceeded the time limit of %d seconds.\n", TIME_LIMIT);
        secondsTaken = TIME_LIMIT; // Cap the time taken
    }
    
    // Remove the newline character from userInput
    userInput[strcspn(userInput, "\n")] = 0;

    // Calculate accuracy
    int accuracy = calculateAccuracy(userInput, prompt);

    printf("\nResults:\n");
    printf("Time taken: %.2f seconds\n", secondsTaken);
    printf("Accuracy: %d%%\n", accuracy);
    printf("Your input: \"%s\"\n", userInput);
    printf("Correct prompt: \"%s\"\n", prompt);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char prompt[PROMPT_LENGTH];

    clearScreen();
    displayInstructions();
    generatePrompt(prompt);
    startTypingTest(prompt);

    return 0;
}