//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *phone_number) {
    if (num_entries == MAX_ENTRIES) {
        printf("Phone book is full. Sorry, cannot add any more entries.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone_number, phone_number);
    num_entries++;
}

void remove_entry(char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            break;
        }
    }

    if (i < num_entries) {
        memset(&entries[i], 0, sizeof(entry_t));
        num_entries--;
    } else {
        printf("Entry not found. Sorry, cannot remove.\n");
    }
}

void display_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%d. %s %s\n", i + 1, entries[i].name, entries[i].phone_number);
    }
}

int main() {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    display_entries();

    remove_entry("Jane Doe");

    display_entries();

    return 0;
}