//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 256
#define MAX_INPUT_LENGTH 256

void getRandomText(char *text) {
    const char *sampleText[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of every difficulty lies opportunity.",
        "The only limit to our realization of tomorrow is our doubts of today.",
        "What we think, we become.",
        "Life is 10% what happens to us and 90% how we react to it."
    };
    
    int index = rand() % (sizeof(sampleText) / sizeof(sampleText[0]));
    strcpy(text, sampleText[index]);
}

void displayInstructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be presented with a sentence to type.\n");
    printf("Type the sentence as quickly and accurately as possible.\n");
    printf("Press Enter to start...\n");
    getchar();
}

double getElapsedTime(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) + 
           (end.tv_usec - start.tv_usec) / 1000000.0;
}

void getUserInput(const char *prompt, char *userInput) {
    printf("%s: ", prompt);
    fgets(userInput, MAX_INPUT_LENGTH, stdin);
    userInput[strcspn(userInput, "\n")] = 0; // Remove trailing newline
}

int main() {
    srand(time(NULL));
    char randomText[MAX_TEXT_LENGTH];
    char userInput[MAX_INPUT_LENGTH];
    
    displayInstructions();
    getRandomText(randomText);
    
    printf("Type the following sentence:\n");
    printf("\"%s\"\n", randomText);
    
    struct timeval startTime, endTime;
    gettimeofday(&startTime, NULL);
    
    getUserInput("Your input", userInput);
    
    gettimeofday(&endTime, NULL);
    
    double elapsedTime = getElapsedTime(startTime, endTime);
    
    printf("You took %.2f seconds to type the sentence.\n", elapsedTime);
    
    int correctCharacters = 0;
    int len = strlen(randomText);
    
    for (int i = 0; i < len; i++) {
        if (userInput[i] == randomText[i]) {
            correctCharacters++;
        }
    }
    
    double accuracy = (double)correctCharacters / len * 100;
    printf("You typed %d out of %d characters correctly (%.2f%% accuracy).\n", 
           correctCharacters, len, accuracy);
    
    double wpm = (correctCharacters / 5.0) / (elapsedTime / 60.0);
    printf("Your typing speed is %.2f words per minute.\n", wpm);
    
    printf("Thank you for participating in the typing speed test!\n");
    return 0;
}