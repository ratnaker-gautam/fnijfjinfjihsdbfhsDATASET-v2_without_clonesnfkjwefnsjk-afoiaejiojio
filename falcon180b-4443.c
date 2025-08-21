//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Dictionary;

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading dictionary: %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        Word *w = &dict->words[dict->numWords++];
        strcpy(w->word, word);
        w->count = 0;
    }

    fclose(fp);
}

void checkSpelling(Dictionary *dict, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error checking spelling: %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: word '%s' is too long\n", word);
            continue;
        }

        char *p = word;
        while (*p!= '\0') {
            if (!isalpha(*p)) {
                *p = '\0';
            } else {
                p++;
            }
        }

        Word *w = dict->words;
        while (w < &dict->words[dict->numWords]) {
            if (strcmp(w->word, word) == 0) {
                w->count++;
                break;
            }
            w++;
        }
    }

    fclose(fp);
}

void printMisspelledWords(Dictionary *dict) {
    Word *w = dict->words;
    while (w < &dict->words[dict->numWords]) {
        if (w->count == 0) {
            printf("%s\n", w->word);
        }
        w++;
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s load <dictionary_file> check <text_file>\n", argv[0]);
        return 1;
    }

    Dictionary dict;
    loadDictionary(&dict, argv[2]);
    checkSpelling(&dict, argv[3]);
    printMisspelledWords(&dict);

    return 0;
}