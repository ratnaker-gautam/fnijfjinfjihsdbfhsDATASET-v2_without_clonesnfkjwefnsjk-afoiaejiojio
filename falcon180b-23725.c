//Falcon-180B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(wordFrequency[numWords].word, token);
            wordFrequency[numWords].frequency = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    printWordFrequency(wordFrequency, numWords);

    return 0;
}