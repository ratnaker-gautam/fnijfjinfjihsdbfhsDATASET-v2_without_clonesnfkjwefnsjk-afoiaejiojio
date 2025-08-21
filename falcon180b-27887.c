//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords;

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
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
    char line[1000];
    while (fgets(line, sizeof(line), stdin)) {
        char* word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }
    printWords();
    return 0;
}