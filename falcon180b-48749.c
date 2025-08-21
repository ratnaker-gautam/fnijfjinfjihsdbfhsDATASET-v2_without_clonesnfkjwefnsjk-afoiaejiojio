//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, int age) {
    strncpy(entries[num_entries].name, name, MAX_NAME_LENGTH);
    entries[num_entries].age = age;
    num_entries++;
}

void print_entries() {
    printf("Name\tAge\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\n", entries[i].name, entries[i].age);
    }
}

void sort_entries(int (*compare)(const void*, const void*)) {
    qsort(entries, num_entries, sizeof(entry_t), compare);
}

int compare_age(const void* a, const void* b) {
    entry_t* entry_a = (entry_t*)a;
    entry_t* entry_b = (entry_t*)b;

    if (entry_a->age < entry_b->age) {
        return -1;
    } else if (entry_a->age > entry_b->age) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    add_entry("Alice", 25);
    add_entry("Bob", 30);
    add_entry("Charlie", 20);

    print_entries();

    sort_entries(compare_age);

    printf("\nSorted by age:\n");
    print_entries();

    return 0;
}