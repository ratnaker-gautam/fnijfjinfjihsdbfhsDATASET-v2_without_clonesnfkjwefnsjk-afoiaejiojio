//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

struct Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char word[MAX_WORD_LEN];
    char input[100];
    char* token;
    bool firstWord = true;

    printf("Enter text to translate:\n");
    fgets(input, 100, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        if (firstWord) {
            printf("Alien Language: ");
            firstWord = false;
        }
        addWord(token);
        token = strtok(NULL, " ");
    }

    printWords();

    return 0;
}