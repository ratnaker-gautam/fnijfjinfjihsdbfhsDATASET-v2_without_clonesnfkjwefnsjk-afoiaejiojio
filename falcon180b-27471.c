//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Dictionary;

void loadDictionary(Dictionary *dict) {
    FILE *fp = fopen(DICTIONARY_FILE, "r");
    char line[MAX_WORD_LENGTH];
    Word word;
    int i = 0;

    if (fp == NULL) {
        printf("Error loading dictionary\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        strcpy(word.word, line);
        word.frequency = 1;
        dict->words[i] = word;
        i++;
    }

    dict->numWords = i;
    fclose(fp);
}

void countFrequency(char *text, int textLength, Dictionary *dict) {
    int i, j, k, wordLength;
    char word[MAX_WORD_LENGTH];

    for (i = 0; i < textLength; i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            wordLength = 1;

            while (i < textLength && isalpha(text[i])) {
                strcat(word, &text[i]);
                i++;
                wordLength++;
            }

            for (j = 0; j < dict->numWords; j++) {
                if (strcmp(word, dict->words[j].word) == 0) {
                    dict->words[j].frequency++;
                    break;
                }
            }
        }
    }
}

void printDictionary(Dictionary *dict) {
    int i;

    for (i = 0; i < dict->numWords; i++) {
        printf("%s %d\n", dict->words[i].word, dict->words[i].frequency);
    }
}

int main() {
    char text[MAX_WORD_LENGTH];
    int textLength;
    Dictionary dict;

    printf("Enter text to analyze: ");
    fgets(text, MAX_WORD_LENGTH, stdin);
    textLength = strlen(text);

    loadDictionary(&dict);
    countFrequency(text, textLength, &dict);
    printDictionary(&dict);

    return 0;
}