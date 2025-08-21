//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: statistical
// mailing_list_manager.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Struct to represent a mailing list
typedef struct {
    char* name;
    char* email;
    char* phone;
    char* city;
} MailingList;

// Function to add a new mailing list
void add_mailing_list(MailingList* mailing_list, int size, char* name, char* email, char* phone, char* city) {
    if (size == 0) {
        // If the list is empty, add the new mailing list at the beginning
        mailing_list[0].name = name;
        mailing_list[0].email = email;
        mailing_list[0].phone = phone;
        mailing_list[0].city = city;
    } else {
        // If the list is not empty, add the new mailing list at the end
        mailing_list[size].name = name;
        mailing_list[size].email = email;
        mailing_list[size].phone = phone;
        mailing_list[size].city = city;
    }
    size++;
}

// Function to remove a mailing list
void remove_mailing_list(MailingList* mailing_list, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(mailing_list[i].name, name) == 0) {
            // If the name matches, remove the mailing list
            mailing_list[i].name = NULL;
            mailing_list[i].email = NULL;
            mailing_list[i].phone = NULL;
            mailing_list[i].city = NULL;
            break;
        }
    }
    size--;
}

// Function to display the mailing list
void display_mailing_list(MailingList* mailing_list, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %s, %s, %s, %s\n", mailing_list[i].name, mailing_list[i].email, mailing_list[i].phone, mailing_list[i].city);
    }
}

int main() {
    // Initialize the mailing list
    MailingList mailing_list[100];
    int size = 0;

    // Add a new mailing list
    add_mailing_list(mailing_list, size, "John", "john@example.com", "555-1234", "New York");
    size++;

    // Remove a mailing list
    remove_mailing_list(mailing_list, size, "John");
    size--;

    // Display the mailing list
    display_mailing_list(mailing_list, size);

    return 0;
}