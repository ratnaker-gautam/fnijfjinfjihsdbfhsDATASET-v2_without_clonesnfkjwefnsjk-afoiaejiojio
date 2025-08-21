//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSeparator(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void addWord(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void processLine(char *line) {
    char word[WORD_LENGTH];
    int i = 0;

    toLower(line);
    for (int j = 0; line[j] != '\0'; j++) {
        if (isSeparator(line[j])) {
            if (i > 0) {
                addWord(word);
                i = 0;
            }
            word[0] = '\0';
        } else {
            word[i++] = line[j];
            if (i >= WORD_LENGTH - 1) {
                addWord(word);
                i = 0;
                word[0] = '\0';
            }
        }
    }

    if (i > 0) {
        addWord(word);
    }
}

int main() {
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        processLine(line);
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}