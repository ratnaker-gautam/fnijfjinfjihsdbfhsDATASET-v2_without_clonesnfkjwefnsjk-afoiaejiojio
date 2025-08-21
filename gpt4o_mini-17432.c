//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENTENCES 5
#define MAX_LENGTH 100
#define PROMPT_CHANGE_INTERVAL 3

const char *sentences[MAX_SENTENCES] = {
    "The quick brown fox jumps over the lazy dog.",
    "C programming is both a science and an art.",
    "Learning to code opens up new horizons.",
    "Practice makes progress, not perfection.",
    "Creativity is intelligence having fun."
};

void displayShapeShiftingText(const char *text) {
    printf("\033[1;34m"); // Set text color to blue
    for (int i = 0; i < strlen(text); i++) {
        printf("%c", text[i]);
        fflush(stdout); 
        usleep(100000); // Delay for visual effect
    }
    printf("\033[0m"); // Reset text color
    printf("\n\n");
}

int main() {
    char userInput[MAX_LENGTH];
    char currentSentence[MAX_LENGTH];
    int i;
    
    printf("Welcome to the Shape-Shifting Typing Test!\n");
    printf("Type the following sentences as fast as you can.\n");
    printf("You have %d seconds for each sentence.\n\n", PROMPT_CHANGE_INTERVAL);

    for (i = 0; i < MAX_SENTENCES; i++) {
        strcpy(currentSentence, sentences[i]);
        displayShapeShiftingText(currentSentence);

        time_t startTime = time(NULL);
        printf("Your input: ");
        fgets(userInput, sizeof(userInput), stdin);
        userInput[strcspn(userInput, "\n")] = 0; // Remove newline

        time_t endTime = time(NULL);
        double timeTaken = difftime(endTime, startTime);

        if (timeTaken < PROMPT_CHANGE_INTERVAL) {
            printf("You completed this in %.2f seconds.\n", timeTaken);
        } else {
            printf("You took too long! Time allowed: %d seconds, you took: %.2f seconds.\n", PROMPT_CHANGE_INTERVAL, timeTaken);
        }

        if (strcmp(userInput, currentSentence) == 0) {
            printf("Correct!\n\n");
        } else {
            printf("Incorrect. The correct sentence was:\n%s\n\n", currentSentence);
        }
    }

    printf("Thank you for participating in the Shape-Shifting Typing Test!\n");
    return 0;
}