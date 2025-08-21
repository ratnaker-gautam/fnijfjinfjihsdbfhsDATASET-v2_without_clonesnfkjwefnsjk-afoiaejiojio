//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 2000
#define MAX_ENTRIES 1000

struct entry {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct entry *next;
};

struct index {
    struct entry *entries[MAX_ENTRIES];
};

void create_index(struct index *index) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        index->entries[i] = NULL;
    }
}

void add_entry(struct index *index, char *key, char *value) {
    struct entry *entry = (struct entry *) malloc(sizeof(struct entry));
    strcpy(entry->key, key);
    strcpy(entry->value, value);
    entry->next = NULL;

    if (index->entries[hash(key)] == NULL) {
        index->entries[hash(key)] = entry;
    } else {
        struct entry *temp = index->entries[hash(key)];
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = entry;
    }
}

int hash(char *key) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_ENTRIES;
}

void search_index(struct index *index, char *key) {
    int index_value = hash(key);
    struct entry *entry = index->entries[index_value];

    while (entry!= NULL) {
        if (strcmp(entry->key, key) == 0) {
            printf("Value for key '%s': %s\n", key, entry->value);
            return;
        }
        entry = entry->next;
    }

    printf("No value found for key '%s'\n", key);
}

int main() {
    struct index index;
    create_index(&index);

    add_entry(&index, "apple", "red");
    add_entry(&index, "banana", "yellow");
    add_entry(&index, "cherry", "red");

    search_index(&index, "apple");
    search_index(&index, "banana");
    search_index(&index, "cherry");
    search_index(&index, "orange");

    return 0;
}