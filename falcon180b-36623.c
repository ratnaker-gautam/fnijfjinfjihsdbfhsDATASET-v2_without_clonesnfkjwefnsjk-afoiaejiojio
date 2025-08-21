//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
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
            return 0;
        }
    }
    if (index->numWords >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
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

void searchIndex(Index *index, char *query) {
    int i;
    for (i = 0; i < index->numWords; i++) {
        if (strstr(index->words[i].word, query)!= NULL) {
            printf("Found %s\n", index->words[i].word);
        }
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char query[MAX_WORD_LENGTH];
    Index index;
    initIndex(&index);

    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isalpha(*p)) {
                strcpy(word, p);
                addWord(&index, word);
            }
            p++;
        }
    }

    printf("Enter a search query: ");
    fgets(query, MAX_WORD_LENGTH, stdin);

    searchIndex(&index, query);

    printIndex(&index);

    return 0;
}