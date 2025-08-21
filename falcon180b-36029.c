//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputLine[1024];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        int wordIndex = 0;
        token = strtok(inputLine, ",.!?;:");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(words[wordIndex].word, token, wordLength);
            words[wordIndex].word[wordLength] = '\0';
            words[wordIndex].count = 1;
            wordIndex++;
            if (wordIndex >= MAX_WORDS) {
                break;
            }
            token = strtok(NULL, ",.!?;:");
        }
        numWords = wordIndex;
        qsort(words, numWords, sizeof(WordCount), compareWords);
    }

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}