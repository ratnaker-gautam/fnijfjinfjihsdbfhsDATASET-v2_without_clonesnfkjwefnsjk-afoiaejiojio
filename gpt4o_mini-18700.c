//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define TIME_LIMIT 60

void displayInstructions() {
    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be presented with a sentence to type as fast as possible.\n");
    printf("Your typing speed will be calculated after you finish typing.\n");
    printf("Press Enter when you are ready to start.\n");
    getchar(); // Wait for user to press enter
}

void generateText(char *text) {
    // Sample text to type
    strcpy(text, "The quick brown fox jumps over the lazy dog.");
}

void calculateSpeed(int seconds, int charactersTyped) {
    float wordsPerMinute = (charactersTyped / 5.0) / (seconds / 60.0);
    printf("You typed %d characters in %d seconds.\n", charactersTyped, seconds);
    printf("Your typing speed is: %.2f words per minute.\n", wordsPerMinute);
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char userInput[MAX_TEXT_LENGTH];
    int charactersTyped = 0, secondsPassed = 0;
    time_t startTime, endTime;

    displayInstructions();
    generateText(text);
    
    printf("\nHere is the text you need to type:\n");
    printf("%s\n", text);
    printf("Press Enter to start typing...\n");
    getchar(); // Wait for user to start

    time(&startTime); // Get the start time

    printf("Start typing... You have %d seconds!\n", TIME_LIMIT);
    
    while (secondsPassed < TIME_LIMIT) {
        if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
            charactersTyped += strlen(userInput); // Update typed character count
            if (strcmp(userInput, text) == 0) {
                time(&endTime); // Finish time
                secondsPassed = (int)difftime(endTime, startTime);
                break;
            } else {
                printf("Incorrect! Keep trying.\n");
            }
        }
        time(&endTime);
        secondsPassed = (int)difftime(endTime, startTime);
    }

    if (secondsPassed >= TIME_LIMIT) {
        printf("\nTime's up! You typed for %d seconds.\n", secondsPassed);
    }

    calculateSpeed(secondsPassed, charactersTyped);

    return 0;
}