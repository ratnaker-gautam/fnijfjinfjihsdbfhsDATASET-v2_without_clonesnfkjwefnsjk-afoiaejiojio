//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Defines the structure of a mailing list entry
typedef struct {
    char *name;
    char *email;
} MailingListEntry;

// Defines the structure of a mailing list
typedef struct {
    MailingListEntry *entries;
    int num_entries;
} MailingList;

// Creates a new mailing list
MailingList *create_mailing_list() {
    MailingList *mailing_list = malloc(sizeof(MailingList));
    if (mailing_list == NULL) {
        return NULL;
    }

    mailing_list->entries = NULL;
    mailing_list->num_entries = 0;

    return mailing_list;
}

// Adds an entry to a mailing list
bool add_entry_to_mailing_list(MailingList *mailing_list, char *name, char *email) {
    // Check if the mailing list is valid
    if (mailing_list == NULL) {
        return false;
    }

    // Check if the name and email are valid
    if (name == NULL || email == NULL) {
        return false;
    }

    // Allocate memory for the new entry
    MailingListEntry *new_entry = malloc(sizeof(MailingListEntry));
    if (new_entry == NULL) {
        return false;
    }

    // Copy the name and email into the new entry
    new_entry->name = strdup(name);
    new_entry->email = strdup(email);

    // Add the new entry to the mailing list
    mailing_list->entries = realloc(mailing_list->entries, sizeof(MailingListEntry) * (mailing_list->num_entries + 1));
    if (mailing_list->entries == NULL) {
        free(new_entry);
        return false;
    }

    mailing_list->entries[mailing_list->num_entries] = *new_entry;
    mailing_list->num_entries++;

    // Free the memory allocated for the new entry
    free(new_entry);

    return true;
}

// Prints the entries in a mailing list
void print_mailing_list(MailingList *mailing_list) {
    // Check if the mailing list is valid
    if (mailing_list == NULL) {
        return;
    }

    // Print the header
    printf("Mailing List:\n");

    // Print each entry in the mailing list
    for (int i = 0; i < mailing_list->num_entries; i++) {
        printf("%s <%s>\n", mailing_list->entries[i].name, mailing_list->entries[i].email);
    }
}

// Frees the memory allocated for a mailing list
void free_mailing_list(MailingList *mailing_list) {
    // Check if the mailing list is valid
    if (mailing_list == NULL) {
        return;
    }

    // Free the memory allocated for each entry in the mailing list
    for (int i = 0; i < mailing_list->num_entries; i++) {
        free(mailing_list->entries[i].name);
        free(mailing_list->entries[i].email);
    }

    // Free the memory allocated for the mailing list itself
    free(mailing_list->entries);
    free(mailing_list);
}

// Creates a new mailing list, adds some entries to it, prints it, and then frees it
int main() {
    // Create a new mailing list
    MailingList *mailing_list = create_mailing_list();

    // Add some entries to the mailing list
    add_entry_to_mailing_list(mailing_list, "John Doe", "john.doe@example.com");
    add_entry_to_mailing_list(mailing_list, "Jane Smith", "jane.smith@example.com");
    add_entry_to_mailing_list(mailing_list, "Bill Jones", "bill.jones@example.com");

    // Print the mailing list
    print_mailing_list(mailing_list);

    // Free the mailing list
    free_mailing_list(mailing_list);

    return 0;
}