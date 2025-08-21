//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int getWordCount(char *sentence) {
    int count = 0;
    char *word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCES];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCES, inputFile)!= NULL) {
        int wordCount = getWordCount(sentence);
        if (wordCount > 0) {
            for (int i = 0; i < wordCount; i++) {
                char *word = strtok(sentence, ",.?!;:");
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}