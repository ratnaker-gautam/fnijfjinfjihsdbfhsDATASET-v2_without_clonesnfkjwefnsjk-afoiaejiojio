//Falcon-180B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char inputText[1000000];
    char *token;
    int numWords = 0;
    WordFrequency words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Failed to open input file.\n");
        exit(1);
    }

    fseek(inputFile, 0, SEEK_END);
    int fileSize = ftell(inputFile);
    fseek(inputFile, 0, SEEK_SET);

    fread(inputText, fileSize, 1, inputFile);
    fclose(inputFile);

    token = strtok(inputText, " \n\t.,!?;:\"'()[]{}<>");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }

        int wordLength = strlen(token);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word length exceeds maximum limit.\n");
            exit(1);
        }

        strcpy(words[numWords].word, token);
        words[numWords].frequency = 1;
        numWords++;

        token = strtok(NULL, " \n\t.,!?;:\"'()[]{}<>");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}