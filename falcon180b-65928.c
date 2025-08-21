//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount *wordCounts[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.!?;:");

        while (word!= NULL && numWords < MAX_WORDS) {
            wordCounts[numWords] = (WordCount *)malloc(sizeof(WordCount));

            strcpy(wordCounts[numWords]->word, word);
            wordCounts[numWords]->count = 1;

            numWords++;

            word = strtok(NULL, ",.!?;:");
        }

        if (word!= NULL) {
            printf("Reached maximum number of words.\n");
            break;
        }
    }

    fclose(file);

    qsort(wordCounts, numWords, sizeof(WordCount *), compareWords);

    printf("Word\tCount\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i]->word, wordCounts[i]->count);
    }

    for (int i = 0; i < numWords; i++) {
        free(wordCounts[i]);
    }

    return 0;
}