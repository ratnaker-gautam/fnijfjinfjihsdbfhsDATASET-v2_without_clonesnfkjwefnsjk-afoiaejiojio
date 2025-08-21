//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool isCorrect;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int numWords;
} Dictionary;

char *readWord(FILE *file) {
    char word[MAX_WORD_LENGTH];
    fscanf(file, "%s", word);
    return strdup(word);
}

void addWordToDictionary(Dictionary *dict, char *word) {
    if (dict->numWords >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full!\n");
        return;
    }
    dict->words[dict->numWords] = (Word) {
       .word = strdup(word),
       .isCorrect = false
    };
    dict->numWords++;
}

bool isCorrectWord(char *word, Dictionary *dict) {
    int i;
    for (i = 0; i < dict->numWords; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].isCorrect;
        }
    }
    return false;
}

void markIncorrectWords(Dictionary *dict, FILE *file) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        if (!isCorrectWord(word, dict)) {
            printf("%s\n", word);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    FILE *dictFile = fopen(argv[1], "r");
    if (dictFile == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    Dictionary dict = {0};
    char word[MAX_WORD_LENGTH];
    while (fscanf(dictFile, "%s", word)!= EOF) {
        addWordToDictionary(&dict, word);
    }
    fclose(dictFile);

    FILE *textFile = fopen(argv[2], "r");
    if (textFile == NULL) {
        printf("Error opening text file.\n");
        return 1;
    }

    markIncorrectWords(&dict, textFile);

    fclose(textFile);
    return 0;
}