//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void addWord(WordFrequency *wordFrequency, char *word) {
    int i;
    for (i = 0; i < wordFrequency->count; i++) {
        if (strcmp(wordFrequency[i].word, word) == 0) {
            wordFrequency[i].count++;
            return;
        }
    }
    strcpy(wordFrequency[wordFrequency->count].word, word);
    wordFrequency[wordFrequency->count].count = 1;
    wordFrequency->count++;
}

void printWordFrequencies(WordFrequency *wordFrequency) {
    int i;
    for (i = 0; i < wordFrequency->count; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            addWord(wordFrequency, token);
            token = strtok(NULL, ",.?!;:");
        }
        numWords++;
    }

    printf("Word frequencies:\n");
    printWordFrequencies(wordFrequency);

    return 0;
}