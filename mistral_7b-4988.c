//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define ALPHABET_SIZE 26

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isupper((unsigned char)str[i]))
            str[i] += 32;
    }
}

int hashFunction(char *str) {
    int hash = 0;
    for (int i = 0; str[i] != '\0'; i++)
        hash = ((hash * ALPHABET_SIZE) + (tolower((unsigned char)str[i]))) % MAX_WORDS;
    return hash;
}

void insertWord(Word *wordList, int index, char *str) {
    strcpy(wordList[index].word, str);
    wordList[index].count = 1;
}

int searchWord(Word *wordList, int index, char *str) {
    if (strcmp(wordList[index].word, str) == 0)
        return index;
    return -1;
}

int main() {
    FILE *fp;
    Word *wordList;
    char line[1024], word[WORD_LENGTH];
    int i, index;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Unable to open file.\n");
        exit(1);
    }

    wordList = (Word *)calloc(MAX_WORDS, sizeof(Word));

    while (fgets(line, sizeof(line), fp)) {
        toLowerCase(line);
        sscanf(line, "%s", word);
        index = hashFunction(word) % MAX_WORDS;
        if ((index = searchWord(wordList, index, word)) != -1)
            wordList[index].count++;
        else
            insertWord(wordList, index, word);
    }

    fclose(fp);

    for (i = 0; i < MAX_WORDS; i++) {
        if (wordList[i].count > 0)
            printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    free(wordList);

    return 0;
}