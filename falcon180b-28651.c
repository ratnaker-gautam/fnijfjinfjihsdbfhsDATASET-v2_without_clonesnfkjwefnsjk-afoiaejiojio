//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_NAME 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_NAME][15];
    int num_numbers;
} phone_book_entry;

void add_entry(phone_book_entry* entries, int num_entries, char* name, char* number) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            strcpy(entries[i].numbers[entries[i].num_numbers], number);
            entries[i].num_numbers++;
            return;
        }
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].numbers[0], number);
    entries[num_entries].num_numbers = 1;
    num_entries++;
}

void print_entry(phone_book_entry entry) {
    int i;
    printf("Name: %s\n", entry.name);
    for (i = 0; i < entry.num_numbers; i++) {
        printf("Phone number %d: %s\n", i+1, entry.numbers[i]);
    }
}

void print_entries(phone_book_entry* entries, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        print_entry(entries[i]);
    }
}

int main() {
    phone_book_entry entries[100];
    int num_entries = 0;

    add_entry(entries, num_entries, "Alice", "123-4567");
    add_entry(entries, num_entries, "Alice", "987-6543");
    add_entry(entries, num_entries, "Bob", "555-4321");
    add_entry(entries, num_entries, "Charlie", "111-2222");
    add_entry(entries, num_entries, "Charlie", "333-4444");

    print_entries(entries, num_entries);

    return 0;
}