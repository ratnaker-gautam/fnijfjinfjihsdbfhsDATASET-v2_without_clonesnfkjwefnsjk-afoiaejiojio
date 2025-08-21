//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100000
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(const char *key, const char *value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Database is full\n");
        return;
    }
    Entry *new_entry = &entries[num_entries++];
    strncpy(new_entry->key, key, MAX_KEY_LENGTH);
    strncpy(new_entry->value, value, MAX_VALUE_LENGTH);
}

const char *get_entry(const char *key) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].key, key) == 0) {
            return entries[i].value;
        }
    }
    return NULL;
}

void print_all_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s -> %s\n", entries[i].key, entries[i].value);
    }
}

int main() {
    add_entry("key1", "value1");
    add_entry("key2", "value2");
    add_entry("key3", "value3");
    add_entry("key4", "value4");
    add_entry("key5", "value5");

    print_all_entries();

    const char *value = get_entry("key1");
    printf("%s\n", value);

    return 0;
}