//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} Entry;

void add_entry(Entry entries[], int num_entries, char* name, char* address) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Error: Entry with name %s already exists.\n", name);
            return;
        }
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].address, address);
    num_entries++;
}

void search_entry(Entry entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Entry found:\n");
            printf("Name: %s\n", entries[i].name);
            printf("Address: %s\n", entries[i].address);
            return;
        }
    }

    printf("Error: Entry with name %s not found.\n", name);
}

void delete_entry(Entry entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            return;
        }
    }

    printf("Error: Entry with name %s not found.\n", name);
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "Sherlock Holmes", "221B Baker Street");
    add_entry(entries, num_entries, "Dr. John Watson", "Montague Street");

    search_entry(entries, num_entries, "Sherlock Holmes");
    search_entry(entries, num_entries, "Dr. John Watson");

    delete_entry(entries, num_entries, "Sherlock Holmes");
    delete_entry(entries, num_entries, "Dr. John Watson");

    return 0;
}