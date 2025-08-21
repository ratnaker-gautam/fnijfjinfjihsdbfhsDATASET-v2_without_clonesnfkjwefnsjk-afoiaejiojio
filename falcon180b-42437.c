//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: innovative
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

void addWord(Dictionary* dict, char* word) {
    WordFrequency* wf = &dict->words[dict->size];
    strcpy(wf->word, word);
    wf->count = 1;
    dict->size++;
}

int compareWords(const void* a, const void* b) {
    const WordFrequency* wfA = a;
    const WordFrequency* wfB = b;
    return strcmp(wfA->word, wfB->word);
}

void printWords(Dictionary* dict) {
    qsort(dict->words, dict->size, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < dict->size; i++) {
        printf("%s: %d\n", dict->words[i].word, dict->words[i].count);
    }
}

int main() {
    FILE* fp;
    char word[MAX_WORD_LENGTH];
    Dictionary dict = { 0 };

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    while (fscanf(fp, "%s", word)!= EOF) {
        addWord(&dict, word);
    }
    fclose(fp);

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fscanf(fp, "%s", word)!= EOF) {
        WordFrequency* wf = bsearch(word, dict.words, dict.size, sizeof(WordFrequency), compareWords);
        if (wf == NULL) {
            printf("%s is not in the dictionary.\n", word);
        } else {
            printf("%s: %d\n", word, wf->count);
        }
    }
    fclose(fp);

    return 0;
}