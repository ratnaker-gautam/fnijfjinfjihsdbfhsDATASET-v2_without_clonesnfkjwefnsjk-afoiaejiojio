//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} TextIndex;

void addWord(TextIndex *index, char *word) {
    for (int i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].frequency++;
            return;
        }
    }
    if (index->numWords >= MAX_WORDS) {
        printf("Error: maximum number of words reached\n");
        exit(1);
    }
    strcpy(index->words[index->numWords].word, word);
    index->words[index->numWords].frequency = 1;
    index->numWords++;
}

void printIndex(TextIndex *index) {
    printf("Text Index:\n");
    printf("--------------------\n");
    for (int i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].frequency);
    }
    printf("--------------------\n");
}

int main() {
    char text[MAX_WORD_LENGTH * 100];
    char word[MAX_WORD_LENGTH];
    TextIndex index;
    index.numWords = 0;

    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);

    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);
        addWord(&index, word);
        token = strtok(NULL, ",.?!;:");
    }

    printIndex(&index);

    return 0;
}