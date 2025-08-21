//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_NUM_ELEMENTS 1000
#define MAX_NUM_OPERATIONS 1000

typedef struct {
    int key;
    int value;
} Entry;

void insert_entry(Entry *entries, int size, Entry entry) {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == entry.key) {
            entries[i].value = entry.value;
            return;
        }
    }
    entries[size] = entry;
}

void delete_entry(Entry *entries, int size, int key) {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            entries[i] = entries[size - 1];
            return;
        }
    }
}

void print_entries(Entry *entries, int size) {
    for (int i = 0; i < size; i++) {
        printf("Key: %d, Value: %d\n", entries[i].key, entries[i].value);
    }
}

int main() {
    srand(time(NULL));
    Entry entries[MAX_NUM_ELEMENTS];
    int num_operations = rand() % MAX_NUM_OPERATIONS;
    for (int i = 0; i < num_operations; i++) {
        int key = rand() % MAX_NUM_ELEMENTS;
        int value = rand() % MAX_NUM_ELEMENTS;
        if (i % 2 == 0) {
            insert_entry(entries, MAX_NUM_ELEMENTS, (Entry){key, value});
        } else {
            delete_entry(entries, MAX_NUM_ELEMENTS, key);
        }
    }
    print_entries(entries, MAX_NUM_ELEMENTS);
    return 0;
}