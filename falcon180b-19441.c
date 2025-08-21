//Falcon-180B DATASET v1.0 Category: Data mining ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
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
    char *word;
    int wordCount = 0;
    WordFrequency wordFrequencies[MAX_WORDS];
    int maxWordFrequency = 0;
    int maxWordIndex = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    fseek(inputFile, 0, SEEK_END);
    int fileSize = ftell(inputFile);
    rewind(inputFile);

    fread(inputText, 1, fileSize, inputFile);
    fclose(inputFile);

    char *text = inputText;
    while ((word = strtok(text, " \t\n\r\f\v"))!= NULL) {
        if (wordCount >= MAX_WORDS) {
            printf("Maximum number of words reached.\n");
            exit(1);
        }
        strcpy(wordFrequencies[wordCount].word, word);
        wordFrequencies[wordCount].frequency = 1;
        wordCount++;
        text = NULL;
    }

    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        if (wordFrequencies[i].frequency > maxWordFrequency) {
            maxWordFrequency = wordFrequencies[i].frequency;
            maxWordIndex = i;
        }
    }

    printf("\nMost frequent word: %s\n", wordFrequencies[maxWordIndex].word);
    printf("Frequency: %d\n", wordFrequencies[maxWordIndex].frequency);

    return 0;
}