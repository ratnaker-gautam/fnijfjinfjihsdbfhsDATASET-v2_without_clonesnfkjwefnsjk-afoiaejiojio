//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    if (wordA->frequency > wordB->frequency)
        return -1;
    else if (wordA->frequency < wordB->frequency)
        return 1;
    else
        return 0;
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    WordFrequency words[MAX_NUM_WORDS];
    int numWords = 0;

    char word[MAX_WORD_LENGTH];
    char ch;

    while ((ch = fgetc(inputFile))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int wordLength = 1;

            while ((ch = fgetc(inputFile))!= EOF && isalnum(ch)) {
                if (wordLength >= MAX_WORD_LENGTH - 1) {
                    printf("Error: Word is too long.\n");
                    exit(1);
                }

                word[wordLength] = tolower(ch);
                wordLength++;
            }

            word[wordLength] = '\0';

            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }

            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}