//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int nWords;
} WordIndex;

void initWordIndex(WordIndex *index) {
    index->nWords = 0;
}

int addWord(WordIndex *index, char *word) {
    int i;
    for (i = 0; i < index->nWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].count++;
            return 0;
        }
    }
    if (index->nWords >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded\n");
        return -1;
    }
    strcpy(index->words[index->nWords].word, word);
    index->words[index->nWords].count = 1;
    index->nWords++;
    return 0;
}

int searchWord(WordIndex *index, char *word) {
    int i;
    for (i = 0; i < index->nWords; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            printf("Word '%s' found with count %d\n", word, index->words[i].count);
            return 0;
        }
    }
    printf("Word '%s' not found\n", word);
    return -1;
}

int main() {
    char input[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int i, j;
    WordIndex index;
    initWordIndex(&index);

    printf("Enter a text file name: ");
    scanf("%s", input);

    FILE *fp = fopen(input, "r");
    if (fp == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    while (fscanf(fp, "%s", word)!= EOF) {
        if (strlen(word) > MAX_WORD_LEN) {
            printf("Error: Word too long\n");
            exit(1);
        }
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = tolower(word[i]);
            }
        }
        addWord(&index, word);
    }

    fclose(fp);

    printf("Enter a word to search: ");
    scanf("%s", word);

    searchWord(&index, word);

    return 0;
}