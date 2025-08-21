//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define PROMPT_SIZE 512

void displayInstructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be presented with a sentence to type.\n");
    printf("Type the sentence as quickly and accurately as you can.\n");
    printf("Your typing speed will be calculated in words per minute (WPM).\n");
    printf("Press Enter when you are ready to start...\n");
    getchar(); // Wait for user to press Enter
}

void generatePrompt(char *prompt) {
    // A carefully crafted prompt mimicking Shannon's ideas
    strcpy(prompt, "Information, like energy, must be conserved in order to be meaningful.");
}

void getUserInput(char *input, int bufferSize) {
    printf("Type the following sentence:\n");
    printf("--------------------------------------------------\n");
    printf("Information, like energy, must be conserved in order to be meaningful.\n");
    printf("--------------------------------------------------\n");
    printf("Your Input: ");
    fgets(input, bufferSize, stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

int calculateWPM(const char *input, double seconds) {
    int wordCount = 0;
    
    // Split input into words based on spaces
    const char *delimiters = " ";
    char *token;
    char *inputCopy = strdup(input);
    
    token = strtok(inputCopy, delimiters);
    while (token != NULL) {
        wordCount++;
        token = strtok(NULL, delimiters);
    }
    
    free(inputCopy);
    
    // Words per minute = (number of words / time in seconds) * 60
    return (int)((wordCount / seconds) * 60);
}

void displayResults(int wpm) {
    printf("--------------------------------------------------\n");
    printf("Your Typing Speed: %d WPM\n", wpm);
    printf("Thank you for participating!\n");
}

int main() {
    char prompt[PROMPT_SIZE];
    char userInput[BUFFER_SIZE];
    double timeTaken;
    
    displayInstructions();
    
    generatePrompt(prompt);

    // Start timer
    clock_t startTime = clock();
    
    // Get user input
    getUserInput(userInput, BUFFER_SIZE);
    
    // Calculate time taken in seconds
    clock_t endTime = clock();
    timeTaken = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    // Calculate WPM
    int wpm = calculateWPM(userInput, timeTaken);

    // Display results
    displayResults(wpm);

    return 0;
}