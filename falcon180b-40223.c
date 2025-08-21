//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN + 1];
    char value[MAX_VALUE_LEN + 1];
} entry_t;

int num_entries = 0;
entry_t entries[MAX_ENTRIES];

void add_entry(char *name, char *value) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            strcpy(entries[i].value, value);
            return;
        }
    }
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].value, value);
    num_entries++;
}

void remove_entry(char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i + 1], (num_entries - i - 1) * sizeof(entry_t));
            num_entries--;
            return;
        }
    }
    printf("Error: Entry not found.\n");
}

void update_entry(char *name, char *value) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            strcpy(entries[i].value, value);
            return;
        }
    }
    printf("Error: Entry not found.\n");
}

void print_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s = %s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    add_entry("username", "john");
    add_entry("password", "1234");
    add_entry("email", "john@example.com");
    print_entries();

    update_entry("email", "john@gmail.com");
    print_entries();

    remove_entry("password");
    print_entries();

    return 0;
}