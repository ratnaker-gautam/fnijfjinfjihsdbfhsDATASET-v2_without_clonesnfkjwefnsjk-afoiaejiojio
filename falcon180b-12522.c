//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: detailed
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *file;
    char inputBuffer[MAX_WORD_LENGTH];
    char *word;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_WORD_LENGTH, file)!= NULL) {
        word = inputBuffer;
        while ((word = strtok(word, ",.?!;:\"'"))!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            WordFrequency *currentWord = &wordFrequencies[numWords];
            strcpy(currentWord->word, word);
            currentWord->count++;
            numWords++;
        }
    }

    fclose(file);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}