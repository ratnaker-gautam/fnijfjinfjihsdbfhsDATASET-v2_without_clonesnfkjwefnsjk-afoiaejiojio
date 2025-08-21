//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWords(WordFrequency *wordFrequencies) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFrequencies[i].word[0] = '\0';
        wordFrequencies[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

void addWord(WordFrequency *wordFrequencies, char *word) {
    int index = 0;
    while (index < MAX_WORDS && wordFrequencies[index].word[0]!= '\0') {
        if (strcmp(wordFrequencies[index].word, word) == 0) {
            wordFrequencies[index].count++;
            return;
        }
        index++;
    }

    strcpy(wordFrequencies[index].word, word);
    wordFrequencies[index].count = 1;
}

void printWords(WordFrequency *wordFrequencies) {
    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].word[0]!= '\0') {
            printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];

    initializeWords(wordFrequencies);

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            addWord(wordFrequencies, word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWords(wordFrequencies);

    return 0;
}