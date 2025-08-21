//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordCounts[MAX_WORDS];
int totalWords = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

void addWord(char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }

    strcpy(wordCounts[totalWords].word, word);
    wordCounts[totalWords].count = 1;
    totalWords++;
}

void processWord(char *word) {
    if (strlen(word) > 0) {
        addWord(word);
    }
}

void parseLine(char *line, int startIndex) {
    if (line[startIndex] == '\0') {
        return;
    }

    int endIndex = startIndex;
    char currentWord[MAX_WORD_LENGTH];
    
    while (line[endIndex] != '\0' && !isspace(line[endIndex])) {
        currentWord[endIndex - startIndex] = line[endIndex];
        endIndex++;
    }
    
    currentWord[endIndex - startIndex] = '\0';
    
    processWord(currentWord);
    
    parseLine(line, endIndex + (line[endIndex] ? 1 : 0)); // Move past whitespace
}

void countWordsInFile(FILE *file) {
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        parseLine(line, 0); // Start parsing from the beginning of the line
    }
}

int compare(const void *a, const void *b) {
    WordCount *wcA = (WordCount *)a;
    WordCount *wcB = (WordCount *)b;
    return wcB->count - wcA->count; // Sort in descending order
}

void printWordCounts() {
    qsort(wordCounts, totalWords, sizeof(WordCount), compare);
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    countWordsInFile(file);
    fclose(file);

    printWordCounts();
    return EXIT_SUCCESS;
}