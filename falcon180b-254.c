//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void addWord(WordFrequency *wordFrequencies, int numWords, char *newWord) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordFrequencies[i].word, newWord) == 0) {
            wordFrequencies[i].frequency++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(wordFrequencies[numWords].word, newWord);
    wordFrequencies[numWords].frequency = 1;
    numWords++;
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }
            addWord(wordFrequencies, numWords, word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}