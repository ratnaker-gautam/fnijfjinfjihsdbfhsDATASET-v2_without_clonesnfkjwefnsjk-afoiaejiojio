//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int age;
} Entry;

int num_entries = 0;
Entry entries[MAX_ENTRIES];

void add_entry(char* name, int age) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(entries[num_entries].name, name);
    entries[num_entries].age = age;
    num_entries++;
}

void remove_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }
    num_entries--;
    for (int i = index; i < num_entries; i++) {
        strcpy(entries[i].name, entries[i+1].name);
        entries[i].age = entries[i+1].age;
    }
}

void search_entry(char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nAge: %d\n", entries[i].name, entries[i].age);
            return;
        }
    }
    printf("Error: Entry not found.\n");
}

int main() {
    add_entry("John", 25);
    add_entry("Jane", 30);
    add_entry("Bob", 40);
    search_entry("Jane");
    remove_entry(1);
    search_entry("Jane");
    return 0;
}