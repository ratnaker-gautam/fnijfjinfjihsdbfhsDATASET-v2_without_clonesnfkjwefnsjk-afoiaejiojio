//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 128
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordList[MAX_WORDS];
int totalWords = 0;

void processLine(const char *line) {
    char temp[MAX_LINE_LENGTH];
    strcpy(temp, line);
    char *token = strtok(temp, " \t\n");

    while (token != NULL) {
        // Remove punctuation from the word
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i])) {
                cleanWord[j++] = tolower(token[i]);
            }
        }
        cleanWord[j] = '\0';

        // Check if the word is already in the list
        int found = 0;
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordList[i].word, cleanWord) == 0) {
                wordList[i].count++;
                found = 1;
                break;
            }
        }

        // If not found, add it to the list
        if (!found && totalWords < MAX_WORDS) {
            strcpy(wordList[totalWords].word, cleanWord);
            wordList[totalWords].count = 1;
            totalWords++;
        }

        // Get the next token
        token = strtok(NULL, " \t\n");
    }
}

void printWordCounts() {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

void sortWordCounts() {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = i + 1; j < totalWords; j++) {
            if (wordList[i].count < wordList[j].count) {
                WordCount temp = wordList[i];
                wordList[i] = wordList[j];
                wordList[j] = temp;
            }
        }
    }
}

void usage(const char *programName) {
    fprintf(stderr, "Usage: %s <input_file>\n", programName);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        usage(argv[0]);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        processLine(line);
    }

    fclose(file);

    sortWordCounts();
    printWordCounts();

    return 0;
}