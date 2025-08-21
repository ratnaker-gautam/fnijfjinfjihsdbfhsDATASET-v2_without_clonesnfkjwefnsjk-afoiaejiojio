//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    int id;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries;

void add_entry(char *name, int age, int id) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].name, name, MAX_NAME_LENGTH);
    entries[num_entries].age = age;
    entries[num_entries].id = id;
    num_entries++;
}

void print_entries() {
    printf("ID\tName\tAge\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d\t%s\t%d\n", entries[i].id, entries[i].name, entries[i].age);
    }
}

void search_entries(char *name) {
    int found = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("ID: %d\n", entries[i].id);
            found = 1;
        }
    }
    if (!found) {
        printf("Entry not found.\n");
    }
}

void sort_entries(int (*compare)(const void *, const void *)) {
    qsort(entries, num_entries, sizeof(Entry), compare);
}

int compare_age(const void *a, const void *b) {
    Entry *entry_a = (Entry *)a;
    Entry *entry_b = (Entry *)b;
    return entry_a->age - entry_b->age;
}

int main() {
    add_entry("Alice", 25, 1);
    add_entry("Bob", 30, 2);
    add_entry("Charlie", 20, 3);
    add_entry("Dave", 35, 4);

    print_entries();

    search_entries("Alice");

    sort_entries(compare_age);
    printf("Sorted by age:\n");
    print_entries();

    return 0;
}