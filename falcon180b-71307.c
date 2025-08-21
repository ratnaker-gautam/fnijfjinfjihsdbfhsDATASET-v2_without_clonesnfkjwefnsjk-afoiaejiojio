//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        int i = 0;
        word[i] = '\0';

        while ((wordLength = strcspn(line, ",.!?;:\"'")) > 0) {
            strncat(word, &line[i], wordLength);
            i += wordLength;

            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                exit(1);
            }

            words[numWords].count = 1;
            strcpy(words[numWords].word, word);
            numWords++;

            word[0] = '\0';
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}