//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount *wordCounts, char word[], int *wordCount) {
    int i;
    // Check if word already exists in wordCounts
    for (i = 0; i < *wordCount; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    // Add new word to wordCounts
    strcpy(wordCounts[*wordCount].word, word);
    wordCounts[*wordCount].count = 1;
    (*wordCount)++;
}

void printWordCounts(WordCount wordCounts[], int wordCount) {
    int i;
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount wordCounts[1000];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    // Read input file and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[MAX_WORD_LENGTH - 1] = '\0';
                addWord(wordCounts, word, &wordCount);
            }
            i++;
        }
    }
    fclose(file);
    // Print word counts
    printWordCounts(wordCounts, wordCount);
    return 0;
}