//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: brave
#include <stdio.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    int phone_number;
} entry_t;

void add_entry(entry_t entries[], int num_entries, char* name, int phone_number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    entries[num_entries].phone_number = phone_number;
    num_entries++;
}

void display_entries(entry_t entries[], int num_entries) {
    printf("Phone book entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %d\n", entries[i].name, entries[i].phone_number);
    }
}

void search_entry(entry_t entries[], int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found entry for %s: %d\n", name, entries[i].phone_number);
            return;
        }
    }

    printf("No entry found for %s\n", name);
}

int main() {
    entry_t phone_book[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(phone_book, num_entries, "John Doe", 1234567890);
    add_entry(phone_book, num_entries, "Jane Smith", 9876543210);

    display_entries(phone_book, num_entries);

    search_entry(phone_book, num_entries, "John Doe");
    search_entry(phone_book, num_entries, "Bob Johnson");

    return 0;
}