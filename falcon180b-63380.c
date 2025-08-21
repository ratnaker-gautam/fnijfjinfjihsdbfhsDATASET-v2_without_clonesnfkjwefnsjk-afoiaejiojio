//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: irregular
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordCountA = a;
    const WordCount *wordCountB = b;

    return strcmp(wordCountA->word, wordCountB->word);
}

void countWords(FILE *file, WordCount words[], int *numWords) {
    char word[MAX_WORD_LENGTH];
    char ch;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int i = 1;

            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (i < MAX_WORD_LENGTH - 1) {
                    word[i++] = tolower(ch);
                }
            }

            word[i] = '\0';

            for (int j = 0; j < *numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
        }
    }
}

void printWords(WordCount words[], int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    int numWords = 0;

    countWords(file, words, &numWords);

    fclose(file);

    printWords(words, numWords);

    return 0;
}