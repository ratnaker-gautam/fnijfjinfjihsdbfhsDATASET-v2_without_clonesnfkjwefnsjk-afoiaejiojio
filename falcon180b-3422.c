//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 15

// Phone book entry structure
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} entry_t;

// Phone book structure
typedef struct {
    int num_entries;
    entry_t entries[MAX_ENTRIES];
} phonebook_t;

// Function to add an entry to the phone book
void add_entry(phonebook_t* pb, char* name, char* number) {
    int i;
    for (i = 0; i < pb->num_entries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            // Entry already exists, update phone number
            strcpy(pb->entries[i].number, number);
            return;
        }
    }
    // Add new entry
    strcpy(pb->entries[pb->num_entries].name, name);
    strcpy(pb->entries[pb->num_entries].number, number);
    pb->num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(phonebook_t* pb, char* name) {
    int i;
    for (i = 0; i < pb->num_entries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            // Entry found
            return i;
        }
    }
    // Entry not found
    return -1;
}

// Function to display all entries in the phone book
void display_entries(phonebook_t* pb) {
    int i;
    for (i = 0; i < pb->num_entries; i++) {
        printf("%s - %s\n", pb->entries[i].name, pb->entries[i].number);
    }
}

// Function to sort entries alphabetically by name
void sort_entries(phonebook_t* pb) {
    int i, j;
    char temp_name[MAX_NAME_LEN];
    char temp_number[MAX_NUMBER_LEN];
    for (i = 0; i < pb->num_entries - 1; i++) {
        for (j = i + 1; j < pb->num_entries; j++) {
            if (strcmp(pb->entries[i].name, pb->entries[j].name) > 0) {
                // Swap entries
                strcpy(temp_name, pb->entries[i].name);
                strcpy(pb->entries[i].name, pb->entries[j].name);
                strcpy(pb->entries[j].name, temp_name);

                strcpy(temp_number, pb->entries[i].number);
                strcpy(pb->entries[i].number, pb->entries[j].number);
                strcpy(pb->entries[j].number, temp_number);
            }
        }
    }
}

// Main function
int main() {
    phonebook_t pb;
    pb.num_entries = 0;

    // Initialize phone book with sample data
    add_entry(&pb, "John Doe", "555-1234");
    add_entry(&pb, "Jane Smith", "555-5678");
    add_entry(&pb, "Bob Johnson", "555-9012");

    // Display unsorted phone book
    printf("Unsorted Phone Book:\n");
    display_entries(&pb);

    // Sort phone book alphabetically by name
    sort_entries(&pb);

    // Display sorted phone book
    printf("\nSorted Phone Book:\n");
    display_entries(&pb);

    return 0;
}