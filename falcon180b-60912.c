//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void initDictionary(Dictionary *dict) {
    dict->size = 0;
}

int addWord(Dictionary *dict, char *word) {
    int i;
    for (i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].frequency++;
            return 1;
        }
    }
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        return 0;
    }
    strcpy(dict->words[dict->size].word, word);
    dict->words[dict->size].length = strlen(word);
    dict->words[dict->size].frequency = 1;
    dict->size++;
    return 1;
}

int isWord(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    FILE *inputFile;
    char inputLine[MAX_WORD_LENGTH + 1];
    char *token;
    Dictionary dict;
    initDictionary(&dict);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputLine, MAX_WORD_LENGTH + 1, inputFile)!= NULL) {
        token = strtok(inputLine, ",.?!;:\n");
        while (token!= NULL) {
            if (isWord(token)) {
                addWord(&dict, token);
            }
            token = strtok(NULL, ",.?!;:\n");
        }
    }

    fclose(inputFile);

    printf("Dictionary size: %d\n", dict.size);

    return 0;
}