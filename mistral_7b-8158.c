//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char str[WORD_LENGTH];
    int count;
} Word;

Word wordList[MAX_WORDS];
int wordIndex = 0;

void addWord(char* word) {
    if (wordIndex >= MAX_WORDS) {
        printf("Error: Word list is full.\n");
        return;
    }

    int i;
    for (i = 0; i < wordIndex; i++) {
        if (strcmp(wordList[i].str, word) == 0) {
            wordList[i].count++;
            return;
        }
    }

    strcpy(wordList[wordIndex].str, word);
    wordList[wordIndex].count = 1;
    wordIndex++;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s.\n", argv[1]);
        return 1;
    }

    char word[WORD_LENGTH];
    int inWord = 0;

    while (fscanf(fp, "%s%*c", word) != EOF) {
        if (strlen(word) > 0) {
            if (inWord) {
                addWord(word);
            } else {
                inWord = 1;
                strcpy(wordList[wordIndex].str, word);
            }
        }
    }

    fclose(fp);

    printf("\nCyberpunk Word Count Report:\n");

    for (int i = 0; i < wordIndex; i++) {
        printf("%s: %d\n", wordList[i].str, wordList[i].count);
    }

    return 0;
}