//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: calm
/*
 * A simple mailing list manager program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIST_SIZE 100
#define MAX_EMAIL_LEN 100

// Structure to represent an email address
typedef struct {
    char email[MAX_EMAIL_LEN];
    bool subscribed;
} Email;

// Function to add a new email address to the mailing list
void add_email(Email* list, char* email) {
    // Check if the list is full
    if (list->subscribed) {
        printf("Mailing list is full. Cannot add new email.\n");
        return;
    }

    // Add the email to the list
    strcpy(list->email, email);
    list->subscribed = true;
}

// Function to remove an email address from the mailing list
void remove_email(Email* list, char* email) {
    // Check if the email exists in the list
    if (!list->subscribed) {
        printf("Email not found in the mailing list.\n");
        return;
    }

    // Remove the email from the list
    list->subscribed = false;
}

// Function to display the mailing list
void display_list(Email* list) {
    // Check if the list is empty
    if (!list->subscribed) {
        printf("Mailing list is empty.\n");
        return;
    }

    // Display the emails in the list
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        if (list[i].subscribed) {
            printf("Email %d: %s\n", i, list[i].email);
        }
    }
}

int main() {
    // Initialize the mailing list
    Email list[MAX_LIST_SIZE];
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        list[i].subscribed = false;
    }

    // Add some email addresses to the list
    add_email(&list[0], "john.doe@example.com");
    add_email(&list[1], "jane.doe@example.com");
    add_email(&list[2], "john.smith@example.com");

    // Display the mailing list
    display_list(list);

    // Remove an email address from the list
    remove_email(&list[1], "jane.doe@example.com");

    // Display the updated mailing list
    display_list(list);

    return 0;
}