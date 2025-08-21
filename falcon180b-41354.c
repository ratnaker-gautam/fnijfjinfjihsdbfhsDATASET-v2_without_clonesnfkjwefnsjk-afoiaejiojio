//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

typedef struct {
    int size;
    WordCount *words;
} WordIndex;

void initWordIndex(WordIndex *index) {
    index->size = 0;
    index->words = NULL;
}

void addWord(WordIndex *index, char *word) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->words[i].word, word) == 0) {
            index->words[i].count++;
            break;
        }
    }
    if (i == index->size) {
        index->words = realloc(index->words, sizeof(WordCount) * (index->size + 1));
        index->words[index->size].word[0] = '\0';
        strncpy(index->words[index->size].word, word, MAX_WORD_SIZE - 1);
        index->words[index->size].count = 1;
        index->size++;
    }
}

void printIndex(WordIndex *index) {
    int i;
    for (i = 0; i < index->size; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_SIZE];
    char word[MAX_WORD_SIZE];
    WordIndex index;

    initWordIndex(&index);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_SIZE, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            tolower(word);
            addWord(&index, word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printIndex(&index);

    return 0;
}