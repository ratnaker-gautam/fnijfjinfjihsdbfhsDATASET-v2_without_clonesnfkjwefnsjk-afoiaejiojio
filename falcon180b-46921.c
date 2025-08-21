//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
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
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    WordFrequency *wordFrequencies = NULL;
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                fclose(inputFile);
                return 1;
            }

            WordFrequency *newWord = malloc(sizeof(WordFrequency));
            strcpy(newWord->word, word);
            newWord->count = 1;

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(newWord->word, wordFrequencies[i].word) == 0) {
                    wordFrequencies[i].count++;
                    free(newWord);
                    break;
                }
            }

            if (i == numWords) {
                qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
                wordFrequencies[numWords++] = *newWord;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    free(wordFrequencies);

    return 0;
}