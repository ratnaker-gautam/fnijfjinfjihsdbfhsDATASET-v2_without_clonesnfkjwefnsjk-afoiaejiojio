//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100
#define MAX_NUM_INDEXES 100
#define MAX_NUM_ENTRIES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int index;
} Word;

typedef struct {
    Word words[MAX_NUM_WORDS];
    int numWords;
} Entry;

typedef struct {
    Entry entries[MAX_NUM_ENTRIES];
    int numEntries;
} Index;

int createIndex(Index *index) {
    index->numEntries = 0;
    return 0;
}

int addEntry(Index *index, char *text) {
    Entry entry;
    int i;

    entry.numWords = 0;
    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            strncpy(entry.words[entry.numWords].word, &text[i], MAX_WORD_LENGTH);
            entry.words[entry.numWords].index = index->numEntries;
            entry.numWords++;
        }
    }

    if (entry.numWords > 0) {
        index->entries[index->numEntries] = entry;
        index->numEntries++;
    }

    return 0;
}

int searchIndex(Index *index, char *query) {
    int i, j;
    for (i = 0; i < index->numEntries; i++) {
        for (j = 0; j < index->entries[i].numWords; j++) {
            if (strstr(query, index->entries[i].words[j].word)!= NULL) {
                printf("Entry %d contains the word '%s'.\n", i, index->entries[i].words[j].word);
            }
        }
    }

    return 0;
}

int main() {
    Index index;
    createIndex(&index);

    addEntry(&index, "The quick brown fox jumps over the lazy dog.");
    addEntry(&index, "The lazy dog sleeps all day.");

    searchIndex(&index, "brown");
    searchIndex(&index, "dog");

    return 0;
}