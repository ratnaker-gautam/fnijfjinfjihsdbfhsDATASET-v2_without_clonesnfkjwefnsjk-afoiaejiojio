//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} ContactDatabase;

// Function prototypes
void initializeDatabase(ContactDatabase* db);
void addContact(ContactDatabase* db, const char* name, const char* phone);
void searchContact(const ContactDatabase* db, const char* name);
void displayContacts(const ContactDatabase* db);
void indexContacts(ContactDatabase* db);
int compareContacts(const void* a, const void* b);


// Main function to demonstrate the database system
int main() {
    ContactDatabase db;
    initializeDatabase(&db);

    addContact(&db, "Alice", "123-456-7890");
    addContact(&db, "Bob", "555-123-4567");
    addContact(&db, "Charlie", "987-654-3210");
    addContact(&db, "Diana", "456-789-0123");

    printf("Contacts Database:\n");
    displayContacts(&db);

    indexContacts(&db);
    
    char searchName[NAME_LENGTH];
    printf("\nEnter name to search: ");
    fgets(searchName, sizeof(searchName), stdin);
    strtok(searchName, "\n"); // Remove newline character
    searchContact(&db, searchName);
    
    return 0;
}

void initializeDatabase(ContactDatabase* db) {
    db->count = 0;
}

void addContact(ContactDatabase* db, const char* name, const char* phone) {
    if (db->count < MAX_CONTACTS) {
        strncpy(db->contacts[db->count].name, name, NAME_LENGTH);
        strncpy(db->contacts[db->count].phone, phone, PHONE_LENGTH);
        db->count++;
    } else {
        printf("Database is full. Cannot add more contacts.\n");
    }
}

void searchContact(const ContactDatabase* db, const char* name) {
    for (int i = 0; i < db->count; ++i) {
        if (strcasecmp(db->contacts[i].name, name) == 0) {
            printf("Found: %s - %s\n", db->contacts[i].name, db->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found: %s\n", name);
}

void displayContacts(const ContactDatabase* db) {
    for (int i = 0; i < db->count; i++) {
        printf("%s - %s\n", db->contacts[i].name, db->contacts[i].phone);
    }
}

void indexContacts(ContactDatabase* db) {
    // Sort contacts alphabetically by name
    qsort(db->contacts, db->count, sizeof(Contact), compareContacts);
    printf("\nContacts indexed by name:\n");
    for (int i = 0; i < db->count; ++i) {
        printf("%s - %s\n", db->contacts[i].name, db->contacts[i].phone);
    }
}

int compareContacts(const void* a, const void* b) {
    return strcmp(((Contact*)a)->name, ((Contact*)b)->name);
}