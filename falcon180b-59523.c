//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Data structure to store word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two WordFrequency structures
int compareWordFrequencies(const void* a, const void* b) {
    const WordFrequency* wf1 = (const WordFrequency*)a;
    const WordFrequency* wf2 = (const WordFrequency*)b;

    return strcmp(wf1->word, wf2->word);
}

// Function to read a line from a file and tokenize it into words
void tokenizeLine(char* line, char** tokens) {
    int numTokens = 0;
    char* token = strtok(line, " \t\n\r\f\v.,!?;:\"'()[]{}<>");

    while (token!= NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'()[]{}<>");
    }

    tokens[numTokens] = NULL;
}

// Function to update the frequency of a word in the frequency map
void updateWordFrequency(WordFrequency* frequencyMap, int mapSize, char* word) {
    int i = 0;

    while (i < mapSize && strcmp(frequencyMap[i].word, word)!= 0) {
        i++;
    }

    if (i == mapSize) {
        if (mapSize >= MAX_WORD_LENGTH) {
            printf("Error: Maximum number of unique words reached.\n");
            exit(1);
        }

        strcpy(frequencyMap[mapSize].word, word);
        frequencyMap[mapSize].frequency = 1;
        mapSize++;
    } else {
        frequencyMap[i].frequency++;
    }
}

// Function to print the word frequency map in descending order
void printWordFrequencyMap(WordFrequency* frequencyMap, int mapSize) {
    qsort(frequencyMap, mapSize, sizeof(WordFrequency), compareWordFrequencies);

    for (int i = 0; i < mapSize; i++) {
        printf("%s: %d\n", frequencyMap[i].word, frequencyMap[i].frequency);
    }
}

// Function to analyze a log file and print the word frequency map
void analyzeLogFile(char* logFilePath) {
    FILE* logFile = fopen(logFilePath, "r");

    if (logFile == NULL) {
        printf("Error: Unable to open log file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency frequencyMap[MAX_WORD_LENGTH];
    int mapSize = 0;

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        char* tokens[MAX_LINE_LENGTH/MAX_WORD_LENGTH];
        int numTokens = 0;

        tokenizeLine(line, tokens);

        for (int i = 0; i < numTokens; i++) {
            char* token = tokens[i];

            while (*token!= '\0' &&!isalpha(*token)) {
                token++;
            }

            if (*token!= '\0') {
                updateWordFrequency(frequencyMap, mapSize, token);
            }
        }
    }

    fclose(logFile);
    printWordFrequencyMap(frequencyMap, mapSize);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s logFilePath\n", argv[0]);
        exit(1);
    }

    analyzeLogFile(argv[1]);

    return 0;
}