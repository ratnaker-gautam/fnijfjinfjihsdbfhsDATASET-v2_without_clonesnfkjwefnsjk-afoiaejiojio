//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_TEXTS 5
#define MAX_LENGTH 200

// Function prototypes
void generateRandomText(char* textBuffer, int length);
void displayInstructions();
void displayFinalResults(double seconds, int typed, int errors);
void clearBuffer();

int main() {
    char texts[MAX_TEXTS][MAX_LENGTH] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of difficulty lies opportunity."
    };

    char input[MAX_LENGTH];
    char currentText[MAX_LENGTH];
    int textIndex;
    int errors = 0;
    
    srand(time(0));
    textIndex = rand() % MAX_TEXTS;
    strncpy(currentText, texts[textIndex], MAX_LENGTH);

    displayInstructions();
    printf("\nType the following text:\n\n%s\n\n", currentText);

    time_t startTime = time(NULL);
    clearBuffer();

    fgets(input, MAX_LENGTH, stdin);
    time_t endTime = time(NULL);

    // Check for typos
    for (int i = 0; i < strlen(currentText); i++) {
        if (input[i] != currentText[i]) {
            errors++;
        }
    }

    double seconds = difftime(endTime, startTime);
    int typedChars = strlen(currentText) < strlen(input) ? strlen(currentText) : strlen(input);

    displayFinalResults(seconds, typedChars, errors);
    return 0;
}

void generateRandomText(char* textBuffer, int length) {
    const char *sampleText = 
        "abcdefghijklmnopqrstuvwxyz "
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ "
        "0123456789";
    for (int i = 0; i < length - 1; i++) {
        textBuffer[i] = sampleText[rand() % (sizeof(sampleText) - 1)];
    }
    textBuffer[length - 1] = '\0'; // Null-terminate the string
}

void displayInstructions() {
    printf("**************** Typing Speed Test ****************\n");
    printf("1. You will be presented with a random piece of text.\n");
    printf("2. Your goal is to type the text as quickly and accurately as possible.\n");
    printf("3. After typing, press Enter to submit your input.\n");
    printf("****************************************************\n");
}

void displayFinalResults(double seconds, int typed, int errors) {
    printf("\n~~~~ Final Results ~~~~\n");
    printf("Time taken: %.2f seconds\n", seconds);
    printf("Total characters typed: %d\n", typed);
    printf("Number of errors: %d\n", errors);
    
    if (seconds > 0) {
        double speed = (typed - errors) / seconds * 60; // Words per minute (WPM)
        printf("Typing speed: %.2f WPM\n", speed);
    }
}

void clearBuffer() {
    fflush(stdin); // Clear the input buffer
}