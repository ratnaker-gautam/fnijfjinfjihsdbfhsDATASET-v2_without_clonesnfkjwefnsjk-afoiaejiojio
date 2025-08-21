//Falcon-180B DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void countWords(char *text, WordFrequency *wordFrequency, int numWords) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordFrequency[i].word) == 0) {
                wordFrequency[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            strcpy(wordFrequency[numWords].word, word);
            wordFrequency[numWords].frequency = 1;
            numWords++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWordFrequencies(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);
    printf("Most Frequent Words:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char text[MAX_WORDS * MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    while (fgets(text, sizeof(text), file)!= NULL) {
        char *newline = strchr(text, '\n');
        if (newline!= NULL) {
            *newline = '\0';
        }
        countWords(text, wordFrequency, numWords);
    }

    printWordFrequencies(wordFrequency, numWords);

    fclose(file);
    return 0;
}