//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    struct WordFrequency wordFrequencies[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        int wordIndex = 0;
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(wordFrequencies[wordIndex].word, token);
            wordFrequencies[wordIndex].frequency = 1;
            wordIndex++;

            if (wordIndex >= MAX_WORDS) {
                break;
            }

            token = strtok(NULL, ",.?!;:");
        }

        wordCount += wordIndex;
    }

    fclose(inputFile);

    qsort(wordFrequencies, wordCount, sizeof(struct WordFrequency), compareWords);

    printf("Word Frequencies:\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}