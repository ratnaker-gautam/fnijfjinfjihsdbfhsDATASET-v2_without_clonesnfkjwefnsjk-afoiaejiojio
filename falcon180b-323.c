//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *w1 = a;
    const WordFrequency *w2 = b;

    return strcmp(w1->word, w2->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *word;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        word = strtok(inputBuffer, ",.?!;:");

        while (word!= NULL) {
            int wordLength = strlen(word);

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                for (int i = 0; i < wordLength; i++) {
                    word[i] = tolower(word[i]);
                }

                int wordIndex = 0;

                while (wordIndex < numWords && strcmp(wordFrequencies[wordIndex].word, word)!= 0) {
                    wordIndex++;
                }

                if (wordIndex == numWords) {
                    if (numWords >= MAX_WORDS) {
                        printf("Error: too many unique words.\n");
                        fclose(inputFile);
                        return 1;
                    }

                    strcpy(wordFrequencies[numWords].word, word);
                    wordFrequencies[numWords].count = 1;
                    numWords++;
                } else {
                    wordFrequencies[wordIndex].count++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}