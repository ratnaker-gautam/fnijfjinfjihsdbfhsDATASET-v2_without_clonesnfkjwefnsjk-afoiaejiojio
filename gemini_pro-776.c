//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100  // Maximum size of the mailing list
#define MAX_EMAIL_LENGTH 50 // Maximum length of an email address
#define MAX_NAME_LENGTH 50  // Maximum length of a name

// Define the structure of a mailing list entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} mailing_list_entry;

// Define the structure of the mailing list manager
typedef struct {
    mailing_list_entry entries[MAX_LIST_SIZE];  // Array of mailing list entries
    int num_entries;                            // Number of entries in the list
} mailing_list_manager;

// Function to initialize the mailing list manager
void mailing_list_manager_init(mailing_list_manager *manager) {
    manager->num_entries = 0;
}

// Function to add an entry to the mailing list
void mailing_list_manager_add(mailing_list_manager *manager, char *name, char *email) {
    // Check if the list is full
    if (manager->num_entries >= MAX_LIST_SIZE) {
        printf("Error: mailing list is full\n");
        return;
    }

    // Add the entry to the list
    strcpy(manager->entries[manager->num_entries].name, name);
    strcpy(manager->entries[manager->num_entries].email, email);
    manager->num_entries++;
}

// Function to remove an entry from the mailing list
void mailing_list_manager_remove(mailing_list_manager *manager, char *name) {
    // Find the entry to remove
    int index = -1;
    for (int i = 0; i < manager->num_entries; i++) {
        if (strcmp(manager->entries[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the entry was not found, print an error message
    if (index == -1) {
        printf("Error: entry not found\n");
        return;
    }

    // Remove the entry from the list
    for (int i = index; i < manager->num_entries - 1; i++) {
        manager->entries[i] = manager->entries[i + 1];
    }
    manager->num_entries--;
}

// Function to print the mailing list
void mailing_list_manager_print(mailing_list_manager *manager) {
    // Print the header
    printf("Name\t\tEmail\n");

    // Print the entries
    for (int i = 0; i < manager->num_entries; i++) {
        printf("%s\t\t%s\n", manager->entries[i].name, manager->entries[i].email);
    }
}

// Main function
int main() {
    // Initialize the mailing list manager
    mailing_list_manager manager;
    mailing_list_manager_init(&manager);

    // Add some entries to the list
    mailing_list_manager_add(&manager, "John Doe", "john.doe@example.com");
    mailing_list_manager_add(&manager, "Jane Doe", "jane.doe@example.com");
    mailing_list_manager_add(&manager, "Jack Doe", "jack.doe@example.com");

    // Print the list
    mailing_list_manager_print(&manager);

    // Remove an entry from the list
    mailing_list_manager_remove(&manager, "Jane Doe");

    // Print the list again
    mailing_list_manager_print(&manager);

    return 0;
}