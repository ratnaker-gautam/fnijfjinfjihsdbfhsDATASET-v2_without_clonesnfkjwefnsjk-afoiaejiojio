//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords;

void addWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i;
    numWords = 0;

    printf("Enter text to analyze:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            int j;
            for (j = 0; j < strlen(token); j++) {
                if (!isalpha(token[j])) {
                    token[j] = '\0';
                    break;
                }
            }
            addWord(token);
        }
        token = strtok(NULL, " ");
    }

    printf("Word frequency:\n");
    printWords();

    return 0;
}