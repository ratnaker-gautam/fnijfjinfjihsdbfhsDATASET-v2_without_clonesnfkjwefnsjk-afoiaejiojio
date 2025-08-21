//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

typedef struct {
    char name[50];
    char phone[15];
} entry_t;

void add_entry(entry_t* entries, int count, char* name, char* phone) {
    if (count >= MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    strcpy(entries[count].name, name);
    strcpy(entries[count].phone, phone);
    count++;
}

void remove_entry(entry_t* entries, int count, char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i + 1], (count - i - 1) * sizeof(entry_t));
            count--;
            return;
        }
    }

    printf("Entry not found!\n");
}

void search_entry(entry_t* entries, int count, char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", entries[i].name, entries[i].phone);
            return;
        }
    }

    printf("Entry not found!\n");
}

void print_entries(entry_t* entries, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("Name: %s\nPhone: %s\n", entries[i].name, entries[i].phone);
    }
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int count = 0;

    add_entry(entries, count, "John Smith", "555-1234");
    add_entry(entries, count, "Jane Doe", "555-5678");

    print_entries(entries, count);

    remove_entry(entries, count, "John Smith");

    print_entries(entries, count);

    search_entry(entries, count, "Jane Doe");

    return 0;
}