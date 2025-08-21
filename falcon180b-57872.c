//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void initializeDictionary(Dictionary* dict) {
    dict->size = 0;
}

int addWord(Dictionary* dict, char* word) {
    int i;
    for (i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].count++;
            return 0;
        }
    }
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full.\n");
        return -1;
    }
    strcpy(dict->words[dict->size].word, word);
    dict->words[dict->size].count = 1;
    dict->size++;
    return 0;
}

int isWordInDictionary(Dictionary* dict, char* word) {
    int i;
    for (i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    FILE* inputFile;
    char inputBuffer[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    Dictionary dictionary;

    initializeDictionary(&dictionary);

    inputFile = fopen("dictionary.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        return 1;
    }

    while (fscanf(inputFile, "%s", inputBuffer)!= EOF) {
        wordLength = strlen(inputBuffer);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            return 1;
        }
        strcpy(word, inputBuffer);
        addWord(&dictionary, word);
    }

    fclose(inputFile);

    inputFile = fopen("text.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open text file.\n");
        return 1;
    }

    while (fscanf(inputFile, "%s", inputBuffer)!= EOF) {
        wordLength = strlen(inputBuffer);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            return 1;
        }
        strcpy(word, inputBuffer);

        if (!isWordInDictionary(&dictionary, word)) {
            printf("Error: %s is not in the dictionary.\n", word);
        }
    }

    fclose(inputFile);

    return 0;
}