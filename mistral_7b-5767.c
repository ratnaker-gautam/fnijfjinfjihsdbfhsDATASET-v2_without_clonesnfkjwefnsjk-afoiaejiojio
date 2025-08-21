//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void initializeWords(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(Word *words, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    for (int j = 0; j < MAX_WORDS - 1; j++) {
        strcpy(words[j].word, words[j + 1].word);
    }

    strcpy(words[MAX_WORDS - 1].word, word);
    words[MAX_WORDS - 1].count = 1;
}

void processLine(char line[], Word words[]) {
    char word[WORD_LENGTH];
    int state = 0;

    for (int i = 0; i < strlen(line); i++) {
        char c = line[i];

        if (isspace(c) || c == '\n') {
            if (state != 0) {
                word[state] = '\0';
                addWord(words, word);
                state = 0;
            }
        } else {
            word[state] = c;
            state++;

            if (state >= WORD_LENGTH - 1) {
                state--;
            }
        }
    }

    if (state != 0) {
        word[state] = '\0';
        addWord(words, word);
    }
}

int main() {
    char input[1024];
    Word words[MAX_WORDS];

    initializeWords(words);

    while (fgets(input, sizeof(input), stdin) != NULL) {
        processLine(input, words);
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}