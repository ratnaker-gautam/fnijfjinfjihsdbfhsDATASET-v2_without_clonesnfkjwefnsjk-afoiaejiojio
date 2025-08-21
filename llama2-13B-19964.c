//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry;

entry phone_book[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *phone_number);
void print_entry(entry *entry);
void search_entry(char *name);

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Add some sample entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Print the phone book
    print_entry(phone_book);

    // Search for an entry
    search_entry("John Doe");

    return 0;
}

void add_entry(char *name, char *phone_number) {
    int i;

    // Check if the name is already in the phone book
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Error: %s is already in the phone book.\n", name);
            return;
        }
    }

    // Add the new entry to the phone book
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);
    num_entries++;

    // Print the updated phone book
    print_entry(phone_book);
}

void print_entry(entry *entry) {
    printf("%s %s\n", entry->name, entry->phone_number);
}

void search_entry(char *name) {
    int i;

    // Search for the given name in the phone book
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            print_entry(&phone_book[i]);
            return;
        }
    }

    // If the name is not found, print a message
    printf("Error: %s is not in the phone book.\n", name);
}