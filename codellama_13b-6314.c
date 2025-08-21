//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: modular
// mailing_list_manager.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to store information about a mailing list member
typedef struct {
    char name[100];
    char email[100];
} MailingListMember;

// Define a struct to store information about a mailing list
typedef struct {
    MailingListMember members[100];
    int num_members;
} MailingList;

// Define a function to add a member to a mailing list
void add_member(MailingList* list, char* name, char* email) {
    // Check if the list is full
    if (list->num_members == 100) {
        printf("Mailing list is full.\n");
        return;
    }

    // Add the member to the list
    strcpy(list->members[list->num_members].name, name);
    strcpy(list->members[list->num_members].email, email);
    list->num_members++;
}

// Define a function to remove a member from a mailing list
void remove_member(MailingList* list, char* name) {
    // Check if the list is empty
    if (list->num_members == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    // Find the member in the list
    int i;
    for (i = 0; i < list->num_members; i++) {
        if (strcmp(list->members[i].name, name) == 0) {
            break;
        }
    }

    // Remove the member from the list
    if (i < list->num_members) {
        for (int j = i; j < list->num_members - 1; j++) {
            list->members[j] = list->members[j + 1];
        }
        list->num_members--;
    } else {
        printf("Member not found.\n");
    }
}

// Define a function to print the members of a mailing list
void print_members(MailingList* list) {
    // Check if the list is empty
    if (list->num_members == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    // Print the members of the list
    for (int i = 0; i < list->num_members; i++) {
        printf("%s (%s)\n", list->members[i].name, list->members[i].email);
    }
}

int main() {
    // Create a mailing list
    MailingList list;
    list.num_members = 0;

    // Add some members to the list
    add_member(&list, "John Doe", "johndoe@example.com");
    add_member(&list, "Jane Doe", "janedoe@example.com");
    add_member(&list, "Bob Johnson", "bobjohnson@example.com");

    // Remove a member from the list
    remove_member(&list, "Bob Johnson");

    // Print the members of the list
    print_members(&list);

    return 0;
}