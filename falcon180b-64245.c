//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 1000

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

    strncpy(entries[num_entries].name, name, MAX_NAME_LEN);
    strncpy(entries[num_entries].value, value, MAX_VALUE_LEN);

    num_entries++;
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    num_entries--;

    for (int i = index; i < num_entries; i++) {
        strncpy(entries[i].name, entries[i+1].name, MAX_NAME_LEN);
        strncpy(entries[i].value, entries[i+1].value, MAX_VALUE_LEN);
    }
}

void search_entry(char* name) {
    int index = -1;

    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Entry not found.\n");
    } else {
        printf("Name: %s\nValue: %s\n", entries[index].name, entries[index].value);
    }
}

void list_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%d. Name: %s, Value: %s\n", i+1, entries[i].name, entries[i].value);
    }
}

int main() {
    add_entry("username", "john");
    add_entry("password", "password123");

    list_entries();

    search_entry("username");

    delete_entry(0);

    list_entries();

    return 0;
}