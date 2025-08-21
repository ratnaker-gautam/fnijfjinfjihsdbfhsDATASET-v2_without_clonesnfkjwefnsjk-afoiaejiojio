//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

int compare_entries(const void *a, const void *b) {
    Entry *entry_a = (Entry *) a;
    Entry *entry_b = (Entry *) b;

    if (strcmp(entry_a->name, entry_b->name) == 0) {
        return 0;
    } else if (strcmp(entry_a->name, entry_b->name) < 0) {
        return -1;
    } else {
        return 1;
    }
}

void add_entry(char *name, char *value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        exit(1);
    }

    strncpy(entries[num_entries].name, name, MAX_NAME_LENGTH);
    strncpy(entries[num_entries].value, value, MAX_VALUE_LENGTH);
    num_entries++;
}

void print_entries() {
    qsort(entries, num_entries, sizeof(Entry), compare_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("%s = %s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    add_entry("Sherlock Holmes", "221B Baker Street");
    add_entry("John Watson", "Afghanistan veteran");
    add_entry("Mycroft Holmes", "British government");

    print_entries();

    return 0;
}