//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

void processFile(const char *filename);
void countWords(char *line, int *wordCount);
void toUppercase(char *line);
void toLowercase(char *line);
void replaceWord(char *line, const char *oldWord, const char *newWord);
void printWords(char words[][MAX_WORD_LENGTH], int wordCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;

    printf("Processing file: %s\n", filename);
    while (fgets(line, sizeof(line), file)) {
        // Count words in the line
        int lineWordCount = 0;
        countWords(line, &lineWordCount);
        totalWords += lineWordCount;

        // Convert to uppercase
        toUppercase(line);
        printf("Uppercase line: %s", line);
        
        // Convert back to lowercase
        toLowercase(line);
        printf("Lowercase line: %s", line);

        // Store words for later printing
        char *token = strtok(line, " \n");
        while (token != NULL) {
            strncpy(words[wordCount], token, MAX_WORD_LENGTH);
            words[wordCount][MAX_WORD_LENGTH - 1] = '\0';
            wordCount++;
            token = strtok(NULL, " \n");
        }

        // Replace a specific word with another
        replaceWord(line, "old", "new");
        printf("Replaced 'old' with 'new': %s\n", line);
    }

    printf("Total words counted: %d\n", totalWords);
    printWords(words, wordCount);

    fclose(file);
}

void countWords(char *line, int *wordCount) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        (*wordCount)++;
        token = strtok(NULL, " \n");
    }
}

void toUppercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = toupper(line[i]);
    }
}

void toLowercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = tolower(line[i]);
    }
}

void replaceWord(char *line, const char *oldWord, const char *newWord) {
    char buffer[MAX_LINE_LENGTH];
    char *pos;
    int index = 0;
    int oldWordLen = strlen(oldWord);

    while ((pos = strstr(line, oldWord)) != NULL) {
        // Copy text before the old word
        strncpy(buffer + index, line, pos - line);
        index += pos - line;

        // Copy the new word
        strcpy(buffer + index, newWord);
        index += strlen(newWord);

        // Move past the old word
        line = pos + oldWordLen;
    }

    // Copy the remaining part of the line
    strcpy(buffer + index, line);
    strcpy(line, buffer);
}

void printWords(char words[][MAX_WORD_LENGTH], int wordCount) {
    printf("All unique words (up to the limit of %d):\n", MAX_WORDS);
    for (int i = 0; i < wordCount; i++) {
        printf("%s\n", words[i]);
    }
}