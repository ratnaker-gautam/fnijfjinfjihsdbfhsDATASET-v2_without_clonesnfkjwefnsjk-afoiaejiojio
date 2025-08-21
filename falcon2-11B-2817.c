//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

struct index_entry {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
};

struct index {
    struct index_entry entries[100];
    int num_entries;
};

void create_index(struct index *index) {
    index->num_entries = 0;
}

void add_entry(struct index *index, char *key, char *value) {
    struct index_entry new_entry;
    strcpy(new_entry.key, key);
    strcpy(new_entry.value, value);

    if (index->num_entries >= 100) {
        printf("Index is full, cannot add entry.\n");
        return;
    }

    index->entries[index->num_entries] = new_entry;
    index->num_entries++;
}

char *lookup_entry(struct index *index, char *key) {
    int i;
    for (i = 0; i < index->num_entries; i++) {
        if (strcmp(index->entries[i].key, key) == 0) {
            return index->entries[i].value;
        }
    }
    return NULL;
}

int main() {
    struct index my_index;
    create_index(&my_index);
    add_entry(&my_index, "apple", "red");
    add_entry(&my_index, "banana", "yellow");
    add_entry(&my_index, "orange", "orange");

    printf("apple: %s\n", lookup_entry(&my_index, "apple"));
    printf("banana: %s\n", lookup_entry(&my_index, "banana"));
    printf("orange: %s\n", lookup_entry(&my_index, "orange"));

    return 0;
}