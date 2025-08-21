//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define ALPHABET_SIZE 26

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int indexOf(char *str, char c) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == c) {
            return i;
        }
    }
    return -1;
}

void addWord(Word *words, int *numWords, char *word) {
    if (*numWords >= MAX_WORDS) {
        fprintf(stderr, "Max number of words reached\n");
        exit(EXIT_FAILURE);
    }

    strcpy(words[*numWords].word, word);
    words[*numWords].count = 1;
    (*numWords)++;
}

void incrementCount(Word *words, int numWords, char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    addWord(words, &numWords, word);
}

void loadWordsFromFile(FILE *file, Word *words, int *numWords) {
    char word[WORD_LENGTH];
    char c;

    bool inWord = false;

    while ((c = fgetc(file)) != EOF) {
        if (isspace(c) || c == '\n') {
            if (inWord) {
                toLowerCase(word);
                incrementCount(words, *numWords, word);
                inWord = false;
            }
            continue;
        }

        if (!isAlpha(c)) {
            continue;
        }

        word[0] = c;
        inWord = true;

        int i = 1;
        while (isAlpha(c = fgetc(file))) {
            word[i++] = c;
        }

        toLowerCase(word);
        ungetc(c, file);
        incrementCount(words, *numWords, word);
    }

    if (inWord) {
        toLowerCase(word);
        incrementCount(words, *numWords, word);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");

    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    Word words[MAX_WORDS];
    int numWords = 0;

    loadWordsFromFile(file, words, &numWords);
    fclose(file);

    printf("Top 10 most frequent words:\n");

    for (int i = 0; i < 10 && i < numWords; i++) {
        printf("%d. %s - %d\n", i + 1, words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}