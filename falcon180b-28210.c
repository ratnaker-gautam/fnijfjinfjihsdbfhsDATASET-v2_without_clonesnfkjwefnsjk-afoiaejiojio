//Falcon-180B DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

// Struct to hold a single entry in the database
typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

// Function to compare two entries based on their names
int compare_entries(const void* a, const void* b) {
    const entry_t* entry_a = (const entry_t*)a;
    const entry_t* entry_b = (const entry_t*)b;

    return strcmp(entry_a->name, entry_b->name);
}

// Function to print a single entry
void print_entry(const entry_t* entry) {
    printf("Name: %s\nValue: %s\n", entry->name, entry->value);
}

// Function to query the database based on a given name
void query_database(entry_t* entries, int num_entries, const char* name) {
    qsort(entries, num_entries, sizeof(entry_t), compare_entries);

    printf("Querying for name: %s\n", name);

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            print_entry(&entries[i]);
        }
    }
}

int main() {
    // Initialize the database with some entries
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    strcpy(entries[num_entries].name, "John");
    strcpy(entries[num_entries].value, "25");
    num_entries++;

    strcpy(entries[num_entries].name, "Jane");
    strcpy(entries[num_entries].value, "30");
    num_entries++;

    strcpy(entries[num_entries].name, "Bob");
    strcpy(entries[num_entries].value, "40");
    num_entries++;

    // Query the database for a specific name
    query_database(entries, num_entries, "Jane");

    return 0;
}