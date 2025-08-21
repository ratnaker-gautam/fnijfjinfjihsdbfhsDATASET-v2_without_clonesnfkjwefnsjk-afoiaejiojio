//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int value_index;
} IndexEntry;

typedef struct {
    char value[MAX_VALUE_LENGTH];
    int num_entries;
    IndexEntry entries[MAX_NUM_KEYS];
} Index;

void init_index(Index *index) {
    index->num_entries = 0;
}

void add_entry(Index *index, char *key, int value_index) {
    IndexEntry entry;
    strncpy(entry.key, key, MAX_KEY_LENGTH);
    entry.value_index = value_index;
    index->entries[index->num_entries++] = entry;
}

int binary_search(IndexEntry entries[], int num_entries, char *key) {
    int left = 0;
    int right = num_entries - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (strcmp(entries[mid].key, key) == 0) {
            return mid;
        } else if (strcmp(entries[mid].key, key) < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    Index index;
    init_index(&index);

    add_entry(&index, "apple", 1);
    add_entry(&index, "banana", 2);
    add_entry(&index, "cherry", 3);

    int value_index = binary_search(index.entries, index.num_entries, "banana");
    printf("Value index for 'banana': %d\n", value_index);

    return 0;
}