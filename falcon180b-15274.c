//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 30
#define MAX_NUM_LEN 15

// Structure for phone book entry
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
    time_t last_called;
} Entry;

// Function to compare two entries by name
int compare_entries(const void *a, const void *b) {
    const Entry *entry1 = (const Entry *)a;
    const Entry *entry2 = (const Entry *)b;
    return strcmp(entry1->name, entry2->name);
}

// Function to print a single entry
void print_entry(const Entry *entry) {
    printf("%s: %s\n", entry->name, entry->number);
    printf("Last called: %s\n", ctime(&entry->last_called));
}

// Function to print all entries in the phone book
void print_phonebook(Entry *phonebook, int num_entries) {
    qsort(phonebook, num_entries, sizeof(Entry), compare_entries);
    for (int i = 0; i < num_entries; i++) {
        print_entry(&phonebook[i]);
    }
}

// Function to add an entry to the phone book
void add_entry(Entry *phonebook, int num_entries, const char *name, const char *number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full.\n");
        return;
    }
    Entry new_entry;
    strncpy(new_entry.name, name, MAX_NAME_LEN);
    strncpy(new_entry.number, number, MAX_NUM_LEN);
    new_entry.last_called = time(NULL);
    phonebook[num_entries] = new_entry;
    num_entries++;
}

// Function to search for an entry in the phone book
Entry *search_entry(Entry *phonebook, int num_entries, const char *name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return &phonebook[i];
        }
    }
    return NULL;
}

// Function to call an entry in the phone book
void call_entry(Entry *entry) {
    printf("Calling %s...\n", entry->number);
    entry->last_called = time(NULL);
}

int main() {
    Entry phonebook[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize phone book
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phonebook[i].name, "");
        strcpy(phonebook[i].number, "");
        phonebook[i].last_called = 0;
    }

    // Add some entries
    add_entry(phonebook, num_entries, "Alice", "555-1234");
    add_entry(phonebook, num_entries, "Bob", "555-5678");
    add_entry(phonebook, num_entries, "Charlie", "555-9012");

    // Print phone book
    printf("Phone book:\n");
    print_phonebook(phonebook, num_entries);

    // Search for an entry
    Entry *found_entry = search_entry(phonebook, num_entries, "Bob");
    if (found_entry!= NULL) {
        printf("Found entry for Bob.\n");
        call_entry(found_entry);
        print_entry(found_entry);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}