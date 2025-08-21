//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} WordPair;

typedef struct {
    WordPair words[MAX_DICTIONARY_SIZE];
    int numWords;
} Dictionary;

void loadDictionary(Dictionary* dict, FILE* fp) {
    char line[MAX_LINE_LENGTH];
    char* token;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(dict->words[dict->numWords].english, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(dict->words[dict->numWords].cat, token);
        dict->numWords++;
    }
}

int main() {
    FILE* fp;
    Dictionary dict;
    char input[MAX_LINE_LENGTH];
    char* token;
    int i;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file\n");
        exit(1);
    }

    dict.numWords = 0;
    loadDictionary(&dict, fp);
    fclose(fp);

    printf("Enter a sentence to translate:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        for (i = 0; i < dict.numWords; i++) {
            if (strcmp(dict.words[i].english, token) == 0) {
                printf("%s ", dict.words[i].cat);
                break;
            }
        }
        if (i == dict.numWords) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}