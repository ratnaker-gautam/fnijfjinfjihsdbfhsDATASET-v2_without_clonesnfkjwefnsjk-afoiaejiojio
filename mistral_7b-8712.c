//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} word_t;

void toLower(char *str) {
    int i;
    for (i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

int splitWord(char *str, char *word) {
    int start = 0, i;
    while (isDelimiter(str[start])) start++;
    for (i = 0; i < WORD_LENGTH - 1 && str[start + i]; i++) {
        word[i] = str[start + i];
    }
    word[i] = '\0';
    return i != 0;
}

void addWord(word_t *words, char *word) {
    int i;
    for (i = 0; i < 1000 && strcmp(words[i].word, word); i++);
    if (i < 1000) {
        words[i].count++;
    } else {
        words[i] = (word_t){strdup(word), 1};
    }
}

int main(int argc, char *argv[]) {
    int i, len;
    char *line = NULL;
    size_t lenLine = 0;
    word_t words[MAX_WORDS];
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while (getline(&line, &lenLine, stdin) != -1) {
        char word[WORD_LENGTH];
        toLower(line);
        len = strlen(line);
        for (i = 0; i < len && splitWord(line, word) && i < WORD_LENGTH - 1; i++) {
            addWord(words, word);
        }
    }

    for (i = 0; i < 1000; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    free(line);
    return 0;
}