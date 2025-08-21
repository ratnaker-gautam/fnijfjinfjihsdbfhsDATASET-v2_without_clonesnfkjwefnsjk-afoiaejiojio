//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LENGTH_MAX 20

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    char line[10000];
    char word[WORD_LENGTH_MAX];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, 10000, inputFile)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v,.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(word, token);
            WordFrequency *foundWord = NULL;
            foundWord = bsearch(word, words, numWords, sizeof(WordFrequency), compareWords);
            if (foundWord == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    exit(1);
                }
                strcpy(foundWord->word, word);
                foundWord->count = 1;
                numWords++;
            } else {
                foundWord->count++;
            }
            token = strtok(NULL, " \t\r\n\f\v,.?!;:");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}