//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Word counter structure
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCounter;

// Function to compare two words (case insensitive)
bool compareWords(const char *word1, const char *word2) {
    int len1 = strlen(word1);
    int len2 = strlen(word2);
    int minLen = len1 < len2? len1 : len2;

    for (int i = 0; i < minLen; i++) {
        char c1 = tolower(word1[i]);
        char c2 = tolower(word2[i]);
        if (c1!= c2) {
            return false;
        }
    }

    return true;
}

// Function to initialize a word counter
void initWordCounter(WordCounter *counter, const char *word) {
    strcpy(counter->word, word);
    counter->count = 0;
}

// Function to update the word count
void updateWordCounter(WordCounter *counter) {
    counter->count++;
}

// Function to print the word counts
void printWordCounts(const WordCounter *counters, int numCounters) {
    for (int i = 0; i < numCounters; i++) {
        printf("%s: %d\n", counters[i].word, counters[i].count);
    }
}

// Function to read a line from the input file
char *readLine(FILE *file) {
    char line[MAX_LINE_LENGTH];
    fgets(line, MAX_LINE_LENGTH, file);
    return strdup(line);
}

// Function to tokenize a line of text
void tokenizeLine(const char *line, WordCounter *counters, int numCounters) {
    char *token = strtok(line, ",.?!;:\"'");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numCounters; i++) {
            if (compareWords(token, counters[i].word)) {
                updateWordCounter(&counters[i]);
                break;
            }
        }
        if (i == numCounters) {
            initWordCounter(&counters[numCounters], token);
            numCounters++;
        }
        token = strtok(NULL, ",.?!;:\"'");
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    WordCounter *counters = malloc(sizeof(WordCounter) * 100); // Allocate 100 word counters (can be increased if needed)
    int numCounters = 0;

    char *line = readLine(inputFile);
    while (line!= NULL) {
        tokenizeLine(line, counters, numCounters);
        free(line);
        line = readLine(inputFile);
    }

    fclose(inputFile);

    printWordCounts(counters, numCounters);

    for (int i = 0; i < numCounters; i++) {
        free(counters[i].word);
    }
    free(counters);

    return 0;
}