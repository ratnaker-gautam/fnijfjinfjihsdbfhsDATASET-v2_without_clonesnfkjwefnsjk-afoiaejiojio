//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

void printTopWords(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Top Words:\n");
    for (int i = 0; i < numWords && i < MAX_WORDS; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int index = 0;
            while (index < MAX_WORDS && wordCounts[index].word[0]!= '\0') {
                index++;
            }

            if (index < MAX_WORDS) {
                strcpy(wordCounts[index].word, word);
                wordCounts[index].count++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word[0]!= '\0') {
            numWords++;
        }
    }

    printTopWords(wordCounts, numWords);

    fclose(inputFile);

    return 0;
}