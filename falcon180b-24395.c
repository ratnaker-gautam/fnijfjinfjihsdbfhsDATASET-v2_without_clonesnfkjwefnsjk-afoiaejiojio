//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency wordFrequencies[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int i;

            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }

            strcpy(word, token);

            if (wordCount >= MAX_WORDS) {
                printf("Error: reached maximum number of words.\n");
                fclose(inputFile);
                return 1;
            }

            WordFrequency *frequency = &wordFrequencies[wordCount];

            if (frequency->word[0] == '\0') {
                strcpy(frequency->word, word);
            }

            frequency->count++;

            wordCount++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%-20s %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}