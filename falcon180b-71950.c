//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int length = strlen(line);
        for (int i = 0; i < length; i++) {
            if (isalpha(line[i])) {
                char word[MAX_WORD_LENGTH];
                int j = 0;

                while (isalpha(line[i])) {
                    word[j++] = tolower(line[i]);
                    i++;
                }
                word[j] = '\0';

                for (int k = 0; k < numWords; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }

                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words exceeded.\n");
                    break;
                }

                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(inputFile);

    printWordFrequencies(words, numWords);

    return 0;
}