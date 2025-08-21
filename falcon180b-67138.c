//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
} entry;

entry entries[MAX_ENTRIES];
int num_entries = 0;

int binary_search(char *name) {
    int low = 0;
    int high = num_entries - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (strcmp(entries[mid].name, name) == 0) {
            return mid;
        } else if (strcmp(entries[mid].name, name) < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

void add_entry(char *name, int id) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }

    int index = binary_search(name);

    if (index == -1) {
        strcpy(entries[num_entries].name, name);
        entries[num_entries].id = id;
        num_entries++;
    } else {
        printf("Error: Entry already exists.\n");
    }
}

void delete_entry(char *name) {
    int index = binary_search(name);

    if (index == -1) {
        printf("Error: Entry not found.\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        strcpy(entries[i].name, entries[i + 1].name);
        entries[i].id = entries[i + 1].id;
    }

    num_entries--;
}

int search_entry(char *name) {
    int index = binary_search(name);

    if (index == -1) {
        printf("Error: Entry not found.\n");
        return -1;
    }

    printf("ID: %d\n", entries[index].id);
    return entries[index].id;
}

int main() {
    add_entry("John", 1);
    add_entry("Jane", 2);
    add_entry("Bob", 3);

    search_entry("John");
    delete_entry("Bob");
    search_entry("Bob");

    return 0;
}