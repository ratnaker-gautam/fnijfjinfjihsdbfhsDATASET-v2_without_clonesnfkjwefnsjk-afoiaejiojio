//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void cleanString(char *str);
void toLowerCase(char *str);
void addWord(WordCount *words, int *wordCount, const char *word);
void sortWords(WordCount *words, int wordCount);
void printWordCounts(const WordCount *words, int wordCount);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORDS];
    int wordCount = 0;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        // Clean and process the line
        cleanString(line);
        
        char *token = strtok(line, " ");
        while (token != NULL) {
            addWord(words, &wordCount, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    // Sort words in alphabetical order
    sortWords(words, wordCount);

    // Print the word counts
    printWordCounts(words, wordCount);

    return EXIT_SUCCESS;
}

void cleanString(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (isalnum((unsigned char)*src) || isspace((unsigned char)*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
    toLowerCase(str);
}

void toLowerCase(char *str) {
    for (char *p = str; *p; p++) {
        *p = tolower((unsigned char)*p);
    }
}

void addWord(WordCount *words, int *wordCount, const char *word) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (*wordCount < MAX_WORDS) {
        strcpy(words[*wordCount].word, word);
        words[*wordCount].count = 1;
        (*wordCount)++;
    }
}

void sortWords(WordCount *words, int wordCount) {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWordCounts(const WordCount *words, int wordCount) {
    printf("Word Count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}