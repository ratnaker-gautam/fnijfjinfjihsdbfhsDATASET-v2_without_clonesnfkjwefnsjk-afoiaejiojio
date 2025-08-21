//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 32
#define MAX_NUM_WORDS 1000
#define MAX_INDEX_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_NUM_WORDS];
    int numWords;
} Index;

void InitializeIndex(Index *index) {
    index->numWords = 0;
}

int CompareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void AddWord(Index *index, char *word) {
    if (index->numWords >= MAX_NUM_WORDS) {
        printf("Error: Index is full.\n");
        return;
    }

    WordFrequency *newWord = &index->words[index->numWords];
    strcpy(newWord->word, word);
    newWord->frequency = 1;

    index->numWords++;
}

void PrintIndex(Index *index) {
    qsort(index->words, index->numWords, sizeof(WordFrequency), CompareWords);

    for (int i = 0; i < index->numWords; i++) {
        printf("%s: %d\n", index->words[i].word, index->words[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;
    Index index;

    InitializeIndex(&index);

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH - 1) {
                token[MAX_WORD_LENGTH - 1] = '\0';
            }

            AddWord(&index, token);

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    PrintIndex(&index);

    return 0;
}