//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} entry_t;

int compare(const void *a, const void *b) {
    const entry_t *entry1 = a;
    const entry_t *entry2 = b;

    if (entry1->age < entry2->age) {
        return -1;
    } else if (entry1->age > entry2->age) {
        return 1;
    } else {
        return 0;
    }
}

void add_entry(entry_t *entries, int num_entries, char name[], int age) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    entries[num_entries].age = age;
    num_entries++;
}

void print_entries(entry_t *entries, int num_entries) {
    printf("Name\tAge\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\n", entries[i].name, entries[i].age);
    }
}

void sort_entries(entry_t *entries, int num_entries) {
    qsort(entries, num_entries, sizeof(entry_t), compare);
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "John", 25);
    add_entry(entries, num_entries, "Jane", 30);
    add_entry(entries, num_entries, "Mike", 20);
    add_entry(entries, num_entries, "Emily", 28);

    printf("Unsorted entries:\n");
    print_entries(entries, num_entries);

    sort_entries(entries, num_entries);

    printf("\nSorted entries:\n");
    print_entries(entries, num_entries);

    return 0;
}