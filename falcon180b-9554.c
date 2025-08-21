//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char buffer[1024];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while (fgets(buffer, sizeof(buffer), inputFile)!= NULL) {
        char* wordStart = buffer;
        while (*wordStart!= '\0') {
            if (isalnum(*wordStart)) {
                int wordLength = 0;
                while (isalnum(*(wordStart + wordLength))) {
                    wordLength++;
                }
                if (wordLength > 0) {
                    if (numWords == MAX_WORDS) {
                        printf("Error: Maximum number of words reached.\n");
                        fclose(inputFile);
                        return 1;
                    }
                    strncpy(words[numWords].word, wordStart, MAX_WORD_LENGTH);
                    words[numWords].word[wordLength] = '\0';
                    words[numWords].frequency = 1;
                    numWords++;
                }
            }
            wordStart++;
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}