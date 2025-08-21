//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_SPAM_WORDS 100
#define MAX_LINE_LENGTH 512

// Function prototypes
void loadSpamWords(char spamWords[MAX_SPAM_WORDS][50], int *spamCount);
bool isSpam(char *line, char spamWords[MAX_SPAM_WORDS][50], int spamCount);
void processFile(const char *filename, char spamWords[MAX_SPAM_WORDS][50], int spamCount);

int main() {
    char spamWords[MAX_SPAM_WORDS][50];
    int spamCount = 0;
    
    // Load spam words from a file
    loadSpamWords(spamWords, &spamCount);
    
    if (spamCount == 0) {
        printf("No spam words found. Exiting...\n");
        return 0;
    }

    // Process the input file for spam detection
    char filename[100];
    printf("Enter the filename to check for spam: ");
    scanf("%s", filename);
    
    processFile(filename, spamWords, spamCount);
    
    return 0;
}

// Load spam words from a specified file
void loadSpamWords(char spamWords[MAX_SPAM_WORDS][50], int *spamCount) {
    FILE *file = fopen("spam_words.txt", "r");
    
    if (!file) {
        printf("Could not open spam_words.txt for reading.\n");
        return;
    }

    while (*spamCount < MAX_SPAM_WORDS && fscanf(file, "%49s", spamWords[*spamCount]) != EOF) {
        (*spamCount)++;
    }

    fclose(file);
}

// Check if a line contains spam words
bool isSpam(char *line, char spamWords[MAX_SPAM_WORDS][50], int spamCount) {
    for (int i = 0; i < spamCount; i++) {
        if (strstr(line, spamWords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Process a given file and check for spam
void processFile(const char *filename, char spamWords[MAX_SPAM_WORDS][50], int spamCount) {
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        printf("Could not open %s for reading.\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    bool foundSpam = false;

    printf("Checking file: %s\n", filename);
    
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        if (isSpam(line, spamWords, spamCount)) {
            printf("Spam detected on line %d: %s", lineNumber, line);
            foundSpam = true;
        }
    }

    if (!foundSpam) {
        printf("No spam detected in the file.\n");
    }

    fclose(file);
}