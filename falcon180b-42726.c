//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 256
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_NUM_WORDS];
    int numWords;
} WordFrequency;

void readFile(FILE* file, char* buffer, size_t maxSize) {
    size_t bytesRead = 0;
    while ((bytesRead < maxSize) && (fgets(buffer, maxSize, file)!= NULL)) {
        bytesRead += strlen(buffer);
    }
    buffer[bytesRead - 1] = '\0';
}

void tokenize(char* line, char** tokens) {
    int numTokens = 0;
    char* token = strtok(line, " \t\n\r\f\v");
    while (token!= NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " \t\n\r\f\v");
    }
    tokens[numTokens] = NULL;
}

void countWords(WordFrequency* frequency, char** tokens) {
    for (int i = 0; tokens[i]!= NULL; i++) {
        char* word = tokens[i];
        int len = strlen(word);
        if (len <= MAX_WORD_LENGTH) {
            WordCount* wordCount = &frequency->words[frequency->numWords];
            strncpy(wordCount->word, word, MAX_WORD_LENGTH);
            wordCount->count = 1;
            frequency->numWords++;
        }
    }
}

void printWordFrequency(WordFrequency* frequency) {
    for (int i = 0; i < frequency->numWords; i++) {
        WordCount* wordCount = &frequency->words[i];
        printf("%s: %d\n", wordCount->word, wordCount->count);
    }
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 2;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(inputFile);
        return 3;
    }

    char buffer[MAX_LINE_LENGTH];
    WordFrequency frequency;
    frequency.numWords = 0;

    time_t startTime = time(NULL);
    while (fgets(buffer, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char* line = buffer;
        while (*line!= '\0') {
            if (*line == '\n') {
                *line = '\0';
            }
            line++;
        }
        char** tokens = malloc(MAX_NUM_WORDS * sizeof(char*));
        countWords(&frequency, tokens);
        free(tokens);
    }

    time_t endTime = time(NULL);
    printf("Total words: %d\n", frequency.numWords);
    printf("Elapsed time: %ld seconds\n", endTime - startTime);

    printWordFrequency(&frequency);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}