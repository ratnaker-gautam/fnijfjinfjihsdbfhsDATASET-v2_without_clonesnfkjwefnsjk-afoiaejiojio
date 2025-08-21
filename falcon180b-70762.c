//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdarg.h>
#include <limits.h>
#include <math.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 200

typedef struct entry {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Entry;

typedef struct index {
    Entry entries[MAX_ENTRIES];
    int count;
} Index;

void index_init(Index* index) {
    index->count = 0;
}

void index_add(Index* index, const char* key, const char* value) {
    if (index->count >= MAX_ENTRIES) {
        printf("Index is full. Cannot add more entries.\n");
        return;
    }

    Entry entry;
    strncpy(entry.key, key, MAX_KEY_LEN);
    strncpy(entry.value, value, MAX_VALUE_LEN);

    index->entries[index->count++] = entry;
}

void index_search(Index* index, const char* key) {
    for (int i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            printf("%s: %s\n", key, index->entries[i].value);
        }
    }
}

int main(void) {
    Index index;
    index_init(&index);

    index_add(&index, "apple", "red");
    index_add(&index, "banana", "yellow");
    index_add(&index, "cherry", "red");
    index_add(&index, "date", "brown");
    index_add(&index, "elderberry", "purple");

    printf("Searching for 'banana':\n");
    index_search(&index, "banana");

    printf("\nSearching for 'cherry':\n");
    index_search(&index, "cherry");

    return 0;
}