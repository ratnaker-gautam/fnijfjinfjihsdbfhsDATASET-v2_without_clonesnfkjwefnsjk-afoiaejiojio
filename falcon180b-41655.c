//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_NUMBER 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME];
    char number[MAX_NUMBER];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* number) {
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);
    num_entries++;
}

void delete_entry(int index) {
    num_entries--;
    if (index < num_entries) {
        strcpy(entries[index].name, entries[num_entries].name);
        strcpy(entries[index].number, entries[num_entries].number);
    }
}

void search_entry(char* name) {
    int i = 0;
    while (i < num_entries) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
            break;
        }
        i++;
    }
}

void print_entries() {
    int i = 0;
    while (i < num_entries) {
        printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
        i++;
    }
}

int main() {
    add_entry("Mad Max", "555-1234");
    add_entry("Fury Road", "555-5678");
    add_entry("Immortan Joe", "555-9012");

    print_entries();

    search_entry("Mad Max");

    delete_entry(0);

    print_entries();

    return 0;
}