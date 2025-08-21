//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initWords(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(Word words[], char* word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[0].word, word);
    words[0].count = 1;
}

void printWords(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

void main() {
    Word words[MAX_WORDS];
    initWords(words);
    char message[MAX_WORD_LENGTH];
    char* token;
    while (1) {
        printf("Enter a message: ");
        fgets(message, MAX_WORD_LENGTH, stdin);
        token = strtok(message, " ");
        while (token!= NULL) {
            addWord(words, token);
            token = strtok(NULL, " ");
        }
    }
}