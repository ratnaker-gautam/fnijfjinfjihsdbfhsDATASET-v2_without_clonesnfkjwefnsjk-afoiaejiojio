//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency *words;
    int size;
} Dictionary;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            WordFrequency *existingWord = bsearch(word, dict->words, dict->size, sizeof(WordFrequency), compareWords);
            if (existingWord == NULL) {
                if (dict->size == MAX_DICTIONARY_SIZE) {
                    printf("Error: dictionary is full.\n");
                    exit(1);
                }

                dict->words[dict->size] = (WordFrequency){strdup(word), 1};
                dict->size++;
            } else {
                existingWord->frequency++;
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
}

int isMisspelled(const char *word, Dictionary *dict) {
    WordFrequency *existingWord = bsearch(word, dict->words, dict->size, sizeof(WordFrequency), compareWords);
    return existingWord == NULL || existingWord->frequency == 0;
}

void suggestCorrections(const char *word, Dictionary *dict) {
    char *correctedWord = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
    int correctedWordLength = 0;

    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            char c = toupper(word[i]);

            WordFrequency *existingWord = bsearch(&c, dict->words, dict->size, sizeof(WordFrequency), compareWords);
            if (existingWord!= NULL) {
                strncat(correctedWord, &c, 1);
                correctedWordLength++;
            }
        }
    }

    printf("Did you mean: %s?\n", correctedWord);
    free(correctedWord);
}

int main() {
    Dictionary dict = {NULL, 0};
    loadDictionary(&dict, "dictionary.txt");

    char word[MAX_WORD_LENGTH];
    while (scanf("%s", word)!= EOF) {
        if (isMisspelled(word, &dict)) {
            suggestCorrections(word, &dict);
        }
    }

    return 0;
}