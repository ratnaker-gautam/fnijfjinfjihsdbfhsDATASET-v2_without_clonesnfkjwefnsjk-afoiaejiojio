//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    int len = strlen(name);
    if (len >= MAX_NAME_LEN) {
        printf("Error: Name is too long.\n");
        return;
    }

    len = strlen(value);
    if (len >= MAX_VALUE_LEN) {
        printf("Error: Value is too long.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].value, value);
    num_entries++;
}

void delete_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(entry_t) * (num_entries - i - 1));
            num_entries--;
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

void update_entry(char* name, char* value) {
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
        printf("%s: %s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    srand(time(NULL));

    add_entry("Name", "Value");
    add_entry("Age", "25");
    add_entry("Gender", "Male");
    add_entry("Email", "example@example.com");

    print_entries();

    delete_entry("Age");

    print_entries();

    update_entry("Email", "new_email@example.com");

    print_entries();

    return 0;
}