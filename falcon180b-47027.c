//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} entry_t;

typedef struct {
    int count;
    entry_t entries[MAX_ENTRIES];
} index_t;

void init_index(index_t* index) {
    index->count = 0;
}

int add_entry(index_t* index, const char* key, const char* value) {
    int i;
    for (i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            // update existing entry
            strcpy(index->entries[i].value, value);
            return i;
        }
    }
    // add new entry
    if (index->count >= MAX_ENTRIES) {
        return -1;
    }
    strcpy(index->entries[index->count].key, key);
    strcpy(index->entries[index->count].value, value);
    index->count++;
    return index->count - 1;
}

int search_entry(index_t* index, const char* key) {
    int i;
    for (i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void print_index(index_t* index) {
    int i;
    for (i = 0; i < index->count; i++) {
        printf("%s: %s\n", index->entries[i].key, index->entries[i].value);
    }
}

int main() {
    index_t index;
    init_index(&index);

    add_entry(&index, "apple", "red");
    add_entry(&index, "banana", "yellow");
    add_entry(&index, "cherry", "red");

    print_index(&index);

    int result = search_entry(&index, "banana");
    if (result!= -1) {
        printf("Found entry for banana: %s\n", index.entries[result].value);
    } else {
        printf("No entry found for banana\n");
    }

    return 0;
}