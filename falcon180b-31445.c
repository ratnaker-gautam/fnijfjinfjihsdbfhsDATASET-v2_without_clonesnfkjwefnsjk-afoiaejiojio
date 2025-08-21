//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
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
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char line[100];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, 100, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int len = strlen(token);

            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }

            strncpy(word, token, len);
            word[len] = '\0';

            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}