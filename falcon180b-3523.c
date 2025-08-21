//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} entry_t;

entry_t database[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Error: entry with name '%s' already exists\n", name);
            return;
        }
    }

    strcpy(database[num_entries].name, name);
    strcpy(database[num_entries].value, value);
    num_entries++;
}

void remove_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            memmove(&database[i], &database[i+1], (num_entries - i - 1) * sizeof(entry_t));
            num_entries--;
            return;
        }
    }

    printf("Error: entry with name '%s' not found\n", name);
}

void update_entry(char* name, char* value) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            strcpy(database[i].value, value);
            return;
        }
    }

    printf("Error: entry with name '%s' not found\n", name);
}

void display_entries() {
    if (num_entries == 0) {
        printf("No entries in database\n");
        return;
    }

    printf("Name\tValue\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", database[i].name, database[i].value);
    }
}

int main() {
    add_entry("John", "25");
    add_entry("Jane", "30");
    display_entries();

    update_entry("John", "26");
    display_entries();

    remove_entry("Jane");
    display_entries();

    return 0;
}