//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 100

// Define the structure of an entry in the database
typedef struct {
    char name[MAX_ENTRY_SIZE];
    char profession[MAX_ENTRY_SIZE];
    char kingdom[MAX_ENTRY_SIZE];
} Entry;

// Define the structure of the database
typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} Database;

// Function to compare two entries based on their names
int compare_entries(const void* a, const void* b) {
    const Entry* entry1 = (const Entry*)a;
    const Entry* entry2 = (const Entry*)b;
    return strcmp(entry1->name, entry2->name);
}

// Function to print an entry
void print_entry(const Entry* entry) {
    printf("Name: %s\n", entry->name);
    printf("Profession: %s\n", entry->profession);
    printf("Kingdom: %s\n", entry->kingdom);
    printf("\n");
}

// Function to print the entire database
void print_database(const Database* db) {
    printf("Database:\n");
    for (int i = 0; i < db->count; i++) {
        print_entry(&db->entries[i]);
    }
}

// Function to add an entry to the database
void add_entry(Database* db, const char* name, const char* profession, const char* kingdom) {
    if (db->count >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strncpy(db->entries[db->count].name, name, MAX_ENTRY_SIZE);
    strncpy(db->entries[db->count].profession, profession, MAX_ENTRY_SIZE);
    strncpy(db->entries[db->count].kingdom, kingdom, MAX_ENTRY_SIZE);
    db->count++;
}

// Function to search for an entry in the database
void search_entry(const Database* db, const char* name) {
    Entry key = {.name = name };
    Entry* result = bsearch(&key, db->entries, db->count, sizeof(Entry), compare_entries);
    if (result == NULL) {
        printf("Entry not found.\n");
    } else {
        print_entry(result);
    }
}

int main() {
    // Initialize the database
    Database db = {.entries = { { "", "", "" } },.count = 0 };

    // Add some entries to the database
    add_entry(&db, "Sir Lancelot", "Knight", "Camelot");
    add_entry(&db, "Merlin", "Wizard", "Camelot");
    add_entry(&db, "King Arthur", "King", "Camelot");

    // Print the entire database
    print_database(&db);

    // Search for an entry in the database
    search_entry(&db, "Sir Lancelot");
    search_entry(&db, "Merlin");
    search_entry(&db, "King Arthur");

    return 0;
}