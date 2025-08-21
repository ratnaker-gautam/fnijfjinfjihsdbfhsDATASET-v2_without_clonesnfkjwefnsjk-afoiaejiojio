//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char inputLine[MAX_WORD_LEN];
    char *word;
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(inputLine, MAX_WORD_LEN, inputFile)!= NULL) {
        word = strtok(inputLine, ".,!?;:\"'()[]{}<>");

        while (word!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }

            words[wordCount].word = strdup(word);
            words[wordCount].count = 1;

            wordCount++;

            word = strtok(NULL, ".,!?;:\"'()[]{}<>");
        }
    }

    fclose(inputFile);

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    printf("Word Count:\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}