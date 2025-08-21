//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

int compare(const void *a, const void *b) {
    return strcmp(((WordEntry *)a)->word, ((WordEntry *)b)->word);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void stripPunctuation(char *word) {
    char *src = word, *dst = word;
    while (*src) {
        if (!ispunct((unsigned char)*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

void countWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordEntry wordList[MAX_WORDS];
    int uniqueWordsCount = 0;
    
    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", buffer) != EOF) {
        stripPunctuation(buffer);
        toLowerCase(buffer);

        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < uniqueWordsCount; i++) {
            if (strcmp(wordList[i].word, buffer) == 0) {
                wordList[i].count++;
                found = 1;
                break;
            }
        }

        // If not found, add it to the list
        if (!found && uniqueWordsCount < MAX_WORDS) {
            strcpy(wordList[uniqueWordsCount].word, buffer);
            wordList[uniqueWordsCount].count = 1;
            uniqueWordsCount++;
        }
    }

    fclose(file);

    // Sort the word entries
    qsort(wordList, uniqueWordsCount, sizeof(WordEntry), compare);

    // Display the results
    printf("Word Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < uniqueWordsCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    countWords(argv[1]);
    return EXIT_SUCCESS;
}