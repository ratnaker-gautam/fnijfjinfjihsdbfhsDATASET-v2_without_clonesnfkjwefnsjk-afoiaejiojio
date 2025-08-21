//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 80
#define MAX_WORDS_IN_SENTENCE 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < 26; i++) {
        sprintf(wordCounts[i].word, "a%c", i + 'a');
        wordCounts[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordCounts(WordCount *wordCounts) {
    qsort(wordCounts, 26, sizeof(WordCount), compareWords);

    for (int i = 0; i < 26; i++) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int sentenceWords = 0;
    int totalWords = 0;
    WordCount wordCounts[26];

    initializeWordCounts(wordCounts);

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        sentenceWords = 0;

        char *token = strtok(line, ",.?!;:\"'");

        while (token!= NULL && sentenceWords < MAX_WORDS_IN_SENTENCE) {
            if (isalpha(token[0])) {
                strcpy(word, toupper(token));
                totalWords++;

                int wordIndex = word[0] - 'A';
                wordCounts[wordIndex].count++;
            }

            sentenceWords++;
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    printWordCounts(wordCounts);

    printf("\nTotal words: %d\n", totalWords);

    return 0;
}