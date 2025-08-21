//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

struct entry {
    char name[50];
    char number[15];
};

void add_entry(struct entry entries[], int count, char* name, char* number) {
    if (count >= MAX_ENTRIES) {
        printf("Phone book is full. Cannot add more entries.\n");
        return;
    }

    strcpy(entries[count].name, name);
    strcpy(entries[count].number, number);
    count++;
}

void display_entries(struct entry entries[], int count) {
    printf("Phone Book:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", entries[i].name, entries[i].number);
    }
}

void search_entry(struct entry entries[], int count, char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("%s - %s\n", entries[i].name, entries[i].number);
            return;
        }
    }

    printf("Entry not found.\n");
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    add_entry(entries, count, "John Doe", "123-456-7890");
    add_entry(entries, count, "Jane Smith", "987-654-3210");

    display_entries(entries, count);

    search_entry(entries, count, "John Doe");
    search_entry(entries, count, "Bob Johnson");

    return 0;
}