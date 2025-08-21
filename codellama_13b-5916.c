//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MAILING_LIST_SIZE 100

// Struct to represent a mailing list entry
typedef struct {
    char name[50];
    char email[50];
} MailingListEntry;

// Struct to represent a mailing list
typedef struct {
    MailingListEntry entries[MAX_MAILING_LIST_SIZE];
    int num_entries;
} MailingList;

// Function to add an entry to the mailing list
void add_entry(MailingList *list, const char *name, const char *email) {
    if (list->num_entries < MAX_MAILING_LIST_SIZE) {
        strcpy(list->entries[list->num_entries].name, name);
        strcpy(list->entries[list->num_entries].email, email);
        list->num_entries++;
    } else {
        printf("Mailing list is full\n");
    }
}

// Function to remove an entry from the mailing list
void remove_entry(MailingList *list, const char *name) {
    for (int i = 0; i < list->num_entries; i++) {
        if (strcmp(list->entries[i].name, name) == 0) {
            for (int j = i; j < list->num_entries - 1; j++) {
                list->entries[j] = list->entries[j + 1];
            }
            list->num_entries--;
            break;
        }
    }
}

// Function to display the mailing list
void display_list(MailingList *list) {
    for (int i = 0; i < list->num_entries; i++) {
        printf("%s <%s>\n", list->entries[i].name, list->entries[i].email);
    }
}

int main() {
    MailingList list;
    list.num_entries = 0;

    add_entry(&list, "Alice", "alice@example.com");
    add_entry(&list, "Bob", "bob@example.com");
    add_entry(&list, "Charlie", "charlie@example.com");
    add_entry(&list, "David", "david@example.com");
    add_entry(&list, "Eve", "eve@example.com");

    remove_entry(&list, "Charlie");

    display_list(&list);

    return 0;
}