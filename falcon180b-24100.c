//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_SIZE 100

typedef struct {
    char name[MAX_ENTRY_SIZE];
    int age;
    char address[MAX_ENTRY_SIZE];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, int age, char *address) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: table is full\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    entries[num_entries].age = age;
    strcpy(entries[num_entries].address, address);

    num_entries++;
}

void delete_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Error: entry not found\n");
        return;
    }

    num_entries--;
    for (int i = index; i < num_entries; i++) {
        strcpy(entries[i].name, entries[i + 1].name);
        entries[i].age = entries[i + 1].age;
        strcpy(entries[i].address, entries[i + 1].address);
    }
}

void display_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s\nAge: %d\nAddress: %s\n", entries[i].name, entries[i].age, entries[i].address);
    }
}

int main() {
    add_entry("John", 25, "123 Main St.");
    add_entry("Jane", 30, "456 Elm St.");
    display_entries();

    delete_entry(0);
    display_entries();

    return 0;
}