//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

struct WordDict {
    int size;
    struct Word words[MAX_WORDS];
};

void initDict(struct WordDict* dict) {
    dict->size = 0;
}

int addWord(struct WordDict* dict, char* word) {
    int i;
    for(i=0; i<dict->size; i++) {
        if(strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].count++;
            return i;
        }
    }
    if(dict->size >= MAX_WORDS) {
        printf("Error: dictionary is full\n");
        return -1;
    }
    strcpy(dict->words[dict->size].word, word);
    dict->words[dict->size].count = 1;
    dict->size++;
    return dict->size-1;
}

int getWordCount(struct WordDict* dict, char* word) {
    int i;
    for(i=0; i<dict->size; i++) {
        if(strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].count;
        }
    }
    return 0;
}

int main() {
    FILE* inputFile;
    char line[100];
    char word[MAX_WORD_LEN];
    int wordCount = 0;
    struct WordDict dict;
    initDict(&dict);

    inputFile = fopen("input.txt", "r");
    if(inputFile == NULL) {
        printf("Error: could not open input file\n");
        return 1;
    }

    while(fgets(line, sizeof(line), inputFile)!= NULL) {
        int i, j;
        char* token;
        token = strtok(line, ",.!?;:");
        while(token!= NULL) {
            i = 0;
            while(isalnum(token[i])) {
                word[i] = tolower(token[i]);
                i++;
            }
            word[i] = '\0';
            wordCount += addWord(&dict, word);
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printf("Total words: %d\n", wordCount);

    return 0;
}