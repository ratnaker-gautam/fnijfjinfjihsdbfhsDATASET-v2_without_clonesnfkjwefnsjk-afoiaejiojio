//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordCountA = a;
    const WordCount *wordCountB = b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                fprintf(stderr, "Maximum number of words reached.\n");
                break;
            }

            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                fprintf(stderr, "Word \"%s\" is too long.\n", word);
                continue;
            }

            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}