//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void addWordToDictionary(Dictionary* dict, char* word) {
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full. Cannot add more words.\n");
        return;
    }

    WordFrequency* wf = &dict->words[dict->size];
    strcpy(wf->word, word);
    wf->frequency = 1;

    dict->size++;
}

int findWordInDictionary(Dictionary* dict, char* word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}

void printDictionary(Dictionary* dict) {
    for (int i = 0; i < dict->size; i++) {
        printf("%s: %d\n", dict->words[i].word, dict->words[i].frequency);
    }
}

int main() {
    FILE* inputFile;
    char word[MAX_WORD_LENGTH];
    char line[100];
    Dictionary dict = { 0 };

    inputFile = fopen("dictionary.txt", "r");
    if (inputFile == NULL) {
        printf("Cannot open dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",\n");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LENGTH) {
                addWordToDictionary(&dict, token);
            }
            token = strtok(NULL, ",\n");
        }
    }

    fclose(inputFile);

    inputFile = fopen("text.txt", "r");
    if (inputFile == NULL) {
        printf("Cannot open text file.\n");
        return 1;
    }

    while (fscanf(inputFile, "%s", word)!= EOF) {
        int index = findWordInDictionary(&dict, word);
        if (index == -1) {
            printf("%s is not in the dictionary.\n", word);
        } else {
            dict.words[index].frequency++;
        }
    }

    fclose(inputFile);

    printDictionary(&dict);

    return 0;
}