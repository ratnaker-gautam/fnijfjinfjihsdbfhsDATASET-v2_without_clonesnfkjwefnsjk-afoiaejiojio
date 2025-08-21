//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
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
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    struct WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        for (int i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                wordLength = 0;
                while (isalpha(line[i]) && wordLength < MAX_WORD_LENGTH) {
                    strncat(word, &line[i], 1);
                    i++;
                    wordLength++;
                }
                word[wordLength] = '\0';

                for (int j = 0; j < numWords; j++) {
                    if (strcmp(wordFrequencies[j].word, word) == 0) {
                        wordFrequencies[j].frequency++;
                        break;
                    }
                }

                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }

                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            }
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}