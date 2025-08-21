//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void initializeDictionary(Dictionary* dict) {
    dict->size = 0;
}

int addWord(Dictionary* dict, char* word) {
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        return -1;
    }

    WordFrequency* newWord = &dict->words[dict->size];
    strcpy(newWord->word, word);
    newWord->frequency = 1;

    dict->size++;

    return 0;
}

int loadDictionary(Dictionary* dict, char* filename) {
    FILE* fp = fopen(filename, "r");

    if (fp == NULL) {
        return -1;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        int result = addWord(dict, word);
        if (result!= 0) {
            fclose(fp);
            return result;
        }
    }

    fclose(fp);

    return 0;
}

int saveDictionary(Dictionary* dict, char* filename) {
    FILE* fp = fopen(filename, "w");

    if (fp == NULL) {
        return -1;
    }

    for (int i = 0; i < dict->size; i++) {
        fprintf(fp, "%s\n", dict->words[i].word);
    }

    fclose(fp);

    return 0;
}

int isWordInDictionary(Dictionary* dict, char* word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return 1;
        }
    }

    return 0;
}

int spellCheck(Dictionary* dict, char* word) {
    char* newWord = malloc(MAX_WORD_LENGTH * sizeof(char));
    strcpy(newWord, word);

    tolower(newWord);

    int isCorrect = isWordInDictionary(dict, newWord);

    free(newWord);

    return isCorrect;
}

int main() {
    Dictionary dict;
    initializeDictionary(&dict);

    int result = loadDictionary(&dict, "dictionary.txt");

    if (result!= 0) {
        printf("Error loading dictionary.\n");
        return 1;
    }

    char word[MAX_WORD_LENGTH];

    while (1) {
        printf("Enter a word to check: ");
        scanf("%s", word);

        int isCorrect = spellCheck(&dict, word);

        if (isCorrect == 1) {
            printf("Correct spelling.\n");
        } else {
            printf("Incorrect spelling.\n");
        }
    }

    return 0;
}