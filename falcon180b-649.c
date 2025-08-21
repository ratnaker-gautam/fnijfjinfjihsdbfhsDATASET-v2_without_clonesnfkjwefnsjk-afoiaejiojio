//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} Corpus;

void loadCorpus(Corpus *corpus, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading corpus file: %s\n", filename);
        exit(1);
    }

    corpus->numWords = 0;
    while (fscanf(file, "%s", corpus->words[corpus->numWords].word)!= EOF) {
        corpus->words[corpus->numWords].frequency = 1;
        corpus->numWords++;
    }

    fclose(file);
}

void printSuggestions(Corpus *corpus, const char *word) {
    if (strlen(word) < 3) {
        printf("No suggestions for word length less than 3\n");
        return;
    }

    bool found = false;
    for (int i = 0; i < corpus->numWords; i++) {
        if (strcmp(corpus->words[i].word, word) == 0) {
            printf("%s\n", corpus->words[i].word);
            found = true;
        }
    }

    if (!found) {
        printf("No suggestions found\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <corpus_file> <word>\n", argv[0]);
        return 1;
    }

    Corpus corpus;
    loadCorpus(&corpus, argv[1]);

    char word[MAX_WORD_LENGTH];
    strcpy(word, argv[2]);

    tolower(word);

    printSuggestions(&corpus, word);

    return 0;
}