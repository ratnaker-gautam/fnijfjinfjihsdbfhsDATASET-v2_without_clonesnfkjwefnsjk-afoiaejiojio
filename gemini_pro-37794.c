//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

int main() {
    srand(time(NULL));

    // Initialize variables
    int timeLimit = 60; // Seconds
    int numWords = 100;
    int numChars = 0;
    int numWordsCorrect = 0;
    int numCharsCorrect = 0;
    char input[1000];
    char words[numWords][100];

    // Generate random words
    for (int i = 0; i < numWords; i++) {
        int len = rand() % 10 + 1;
        for (int j = 0; j < len; j++) {
            words[i][j] = (rand() % 26) + 'a';
        }
        words[i][len] = '\0';
    }

    // Start timer
    time_t start = time(NULL);

    // Get user input
    printf("Type as many words as you can in %d seconds:\n", timeLimit);
    scanf("%s", input);

    // Stop timer
    time_t end = time(NULL);
    int timeTaken = end - start;

    // Calculate number of characters and words entered
    numChars = strlen(input);
    int numSpaces = 0;
    for (int i = 0; i < numChars; i++) {
        if (input[i] == ' ') {
            numSpaces++;
        }
    }
    numWords = numSpaces + 1;

    // Check if words are correct
    for (int i = 0; i < numWords; i++) {
        char word[100];
        int len = 0;
        while (input[i] != ' ' && input[i] != '\0') {
            word[len++] = input[i++];
        }
        word[len] = '\0';
        if (strcmp(word, words[i]) == 0) {
            numWordsCorrect++;
            numCharsCorrect += len;
        }
    }

    // Calculate speed
    double speed = (double)numCharsCorrect / timeTaken * 60;

    // Print results
    printf("\nResults:\n");
    printf("  Time taken: %d seconds\n", timeTaken);
    printf("  Number of characters entered: %d\n", numChars);
    printf("  Number of words entered: %d\n", numWords);
    printf("  Number of characters correct: %d\n", numCharsCorrect);
    printf("  Number of words correct: %d\n", numWordsCorrect);
    printf("  Typing speed: %.2f characters per minute\n", speed);

    return 0;
}