//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} Index;

void initIndex(Index *index) {
    index->numWords = 0;
}

int addWord(Index *index, char *word) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].count++;
            return 1;
        }
    }
    if (index->numWords >= MAX_WORDS) {
        return 0;
    }
    strcpy(index->words[index->numWords].word, word);
    index->words[index->numWords].count = 1;
    index->numWords++;
    return 1;
}

void printIndex(Index *index) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].count);
    }
}

int main() {
    char text[100000];
    char word[MAX_WORD_LEN];
    FILE *fp;
    Index index;

    initIndex(&index);

    fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(text, sizeof(text), fp)!= NULL) {
        char *token = strtok(text, ",.?!;:");
        while (token!= NULL) {
            tolower(token);
            if (strlen(token) > MAX_WORD_LEN) {
                token[MAX_WORD_LEN - 1] = '\0';
            }
            if (addWord(&index, token)) {
                printf("Added word: %s\n", token);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printIndex(&index);

    return 0;
}