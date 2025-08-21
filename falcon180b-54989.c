//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_ENTRIES 1000
#define MAX_NUM_INDEXES 10

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    char index_key[MAX_KEY_LENGTH];
    int index_value;
} Index;

Entry entries[MAX_NUM_ENTRIES];
Index indexes[MAX_NUM_INDEXES];
int num_entries = 0;
int num_indexes = 0;

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_NUM_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].key, key);
    strcpy(entries[num_entries].value, value);
    num_entries++;
}

void add_index(char* index_key, int index_value) {
    if (num_indexes >= MAX_NUM_INDEXES) {
        printf("Error: Maximum number of indexes reached.\n");
        return;
    }

    strcpy(indexes[num_indexes].index_key, index_key);
    indexes[num_indexes].index_value = index_value;
    num_indexes++;
}

int search_index(char* key) {
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].index_key, key) == 0) {
            return indexes[i].index_value;
        }
    }
    return -1;
}

void print_entries(char* search_key) {
    int index = search_index(search_key);

    if (index == -1) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].key, entries[index].value) == 0) {
            printf("%s: %s\n", entries[i].key, entries[i].value);
        }
    }
}

int main() {
    add_entry("Name", "John");
    add_entry("Age", "30");
    add_entry("Gender", "Male");
    add_index("Name", 0);
    add_index("Age", 1);
    add_index("Gender", 2);

    print_entries("Name");
    print_entries("Age");
    print_entries("Gender");

    return 0;
}