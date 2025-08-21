//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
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

void shiftLeft(Word* words) {
    for (int i = 0; i < MAX_WORDS - 1; i++) {
        words[i] = words[i + 1];
    }
}

void addWord(Word* words, char* str) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, str) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[MAX_WORDS - 1].word, str);
    words[MAX_WORDS - 1].count = 1;

    shiftLeft(words);
}

int main() {
    Word words[MAX_WORDS];
    char input[1024];
    char* token;

    while (fgets(input, sizeof(input), stdin) != NULL) {
        token = strtok(input, " ,.-+!?");

        while (token != NULL) {
            for (int i = 0; i < 26; i++) {
                token[i] = toupper(token[i]);
            }
            addWord(words, token);
            token = strtok(NULL, " ,.-+!?");
        }
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}