//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = a;
    const WordCount *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords && i < 10; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS] = {{0}};

    while (fscanf(file, "%s", word)!= EOF) {
        word[strcspn(word, "\n")] = '\0'; // remove newline character

        int index = 0;
        while (index < MAX_WORDS && wordCounts[index].word[0]!= '\0') {
            index++;
        }

        if (index >= MAX_WORDS) {
            printf("Reached maximum number of words: %d\n", MAX_WORDS);
            break;
        }

        strcpy(wordCounts[index].word, word);
        wordCounts[index].count++;
    }

    fclose(file);

    printTopWords(wordCounts, MAX_WORDS);

    return 0;
}