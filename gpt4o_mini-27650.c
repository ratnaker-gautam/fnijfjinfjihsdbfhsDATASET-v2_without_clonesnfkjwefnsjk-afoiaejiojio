//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SPAM_WORDS 100
#define MAX_SPAM_WORD_LENGTH 50

typedef struct SpamDetector {
    char spamWords[MAX_SPAM_WORDS][MAX_SPAM_WORD_LENGTH];
    int spamWordCount;
} SpamDetector;

// Function to initialize the SpamDetector with predefined spam words
void initializeSpamDetector(SpamDetector *detector) {
    strcpy(detector->spamWords[0], "win");
    strcpy(detector->spamWords[1], "free");
    strcpy(detector->spamWords[2], "winner");
    strcpy(detector->spamWords[3], "prize");
    strcpy(detector->spamWords[4], "click");
    strcpy(detector->spamWords[5], "buy");
    detector->spamWordCount = 6;
}

// Function to normalize a word: convert to lowercase
void normalize(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to check if the input line contains spam words
bool containsSpam(char *line, SpamDetector *detector) {
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        char normalizedWord[MAX_SPAM_WORD_LENGTH];
        strcpy(normalizedWord, token);
        normalize(normalizedWord);
        
        for (int i = 0; i < detector->spamWordCount; i++) {
            if (strcmp(normalizedWord, detector->spamWords[i]) == 0) {
                return true;
            }
        }
        token = strtok(NULL, " ");
    }
    return false;
}

// Function to process text for spam detection
void processText(FILE *file, SpamDetector *detector) {
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        if (containsSpam(line, detector)) {
            printf("Spam detected at line %d: %s", lineNumber, line);
        }
    }
}

// Main function to run the Spam Detection System
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    SpamDetector detector;
    initializeSpamDetector(&detector);
    processText(file, &detector);

    fclose(file);
    return EXIT_SUCCESS;
}