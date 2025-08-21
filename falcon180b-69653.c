//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 80

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

char sentence[MAX_SENTENCE_LENGTH];
int numWords;
int totalWords;
WordFrequency words[MAX_WORDS];

void init() {
    memset(words, 0, sizeof(words));
    totalWords = 0;
}

void addWord(char *word) {
    int i;
    for (i = 0; i < totalWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (totalWords >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded.\n");
        exit(1);
    }
    strcpy(words[totalWords].word, word);
    words[totalWords].count = 1;
    totalWords++;
}

void printTopWords(int num) {
    int i;
    for (i = 0; i < num && i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    init();
    printf("Enter a sentence:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    char *token = strtok(sentence, ",.!?;:\"'");
    while (token!= NULL) {
        addWord(token);
        token = strtok(NULL, ",.!?;:\"'");
    }
    printTopWords(10);
    return 0;
}