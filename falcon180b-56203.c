//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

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
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    WordFrequency *wordFrequencies;
    int numWords;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    wordFrequencies = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));
    if (wordFrequencies == NULL) {
        printf("Error allocating memory\n");
        fclose(file);
        return 1;
    }

    numWords = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p;
        for (p = line; *p!= '\0'; p++) {
            if (isalpha(*p)) {
                word[0] = tolower(*p);
                wordLength = 1;
                while (isalpha(*(p + wordLength))) {
                    strncat(word, p + wordLength, 1);
                    wordLength++;
                }
                word[wordLength] = '\0';
                for (i = 0; i < numWords; i++) {
                    if (strcmp(wordFrequencies[i].word, word) == 0) {
                        wordFrequencies[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    if (numWords >= MAX_WORDS) {
                        printf("Error: Maximum number of words reached\n");
                        fclose(file);
                        free(wordFrequencies);
                        return 1;
                    }
                    strcpy(wordFrequencies[numWords].word, word);
                    wordFrequencies[numWords].count = 1;
                    numWords++;
                }
            }
        }
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    free(wordFrequencies);
    fclose(file);

    return 0;
}