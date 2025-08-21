//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry database[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: database is full.\n");
        return;
    }
    strcpy(database[num_entries].name, name);
    strcpy(database[num_entries].value, value);
    num_entries++;
}

void remove_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            strcpy(database[i].name, "");
            strcpy(database[i].value, "");
            num_entries--;
            return;
        }
    }
    printf("Error: entry not found.\n");
}

void update_entry(char* name, char* value) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            strcpy(database[i].value, value);
            return;
        }
    }
    printf("Error: entry not found.\n");
}

void search_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Name: %s\nValue: %s\n", database[i].name, database[i].value);
            return;
        }
    }
    printf("Error: entry not found.\n");
}

void print_database() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("Name: %s\nValue: %s\n", database[i].name, database[i].value);
    }
}

int main() {
    add_entry("Ada Lovelace", "First computer programmer");
    add_entry("Grace Hopper", "Invented the first compiler");
    print_database();
    remove_entry("Grace Hopper");
    print_database();
    update_entry("Ada Lovelace", "Mathematician and writer");
    print_database();
    search_entry("Grace Hopper");
    search_entry("Ada Lovelace");
    return 0;
}