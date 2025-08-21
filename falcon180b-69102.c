//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry_t;

entry_t phone_book[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* phone_number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);

    num_entries++;
}

void search_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Name: %s\nPhone Number: %s\n", phone_book[i].name, phone_book[i].phone_number);
            return;
        }
    }

    printf("Entry not found.\n");
}

void delete_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            memmove(&phone_book[i], &phone_book[i + 1], sizeof(entry_t) * (num_entries - i - 1));
            num_entries--;
            printf("Entry deleted.\n");
            return;
        }
    }

    printf("Entry not found.\n");
}

void print_phone_book() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("Name: %s\nPhone Number: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    // Example usage
    add_entry("Alice", "123-4567");
    add_entry("Bob", "456-7890");
    add_entry("Charlie", "789-0123");

    print_phone_book();

    search_entry("Bob");

    delete_entry("Charlie");

    print_phone_book();

    return 0;
}