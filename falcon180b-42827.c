//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(struct WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[1000];
    char *token;
    struct WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:\"'");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(wordFrequencies[numWords].word, token);
            wordFrequencies[numWords].frequency = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}