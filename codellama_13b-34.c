//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store mailing list information
typedef struct {
    char name[50];
    char email[100];
} MailingList;

// Function to add a new email to the mailing list
void add_email(MailingList *list, int size, char *name, char *email) {
    // Check if the mailing list is full
    if (size >= 100) {
        printf("Mailing list is full. Cannot add more emails.\n");
        return;
    }

    // Add the new email to the list
    strcpy(list[size].name, name);
    strcpy(list[size].email, email);
    size++;
}

// Function to remove an email from the mailing list
void remove_email(MailingList *list, int size, char *name) {
    // Check if the email is already in the list
    int index = -1;
    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the email is not in the list, return
    if (index == -1) {
        printf("Email not found in mailing list.\n");
        return;
    }

    // Remove the email from the list
    for (int i = index; i < size - 1; i++) {
        strcpy(list[i].name, list[i + 1].name);
        strcpy(list[i].email, list[i + 1].email);
    }
    size--;
}

// Function to display the mailing list
void display_mailing_list(MailingList *list, int size) {
    printf("Mailing list: \n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s (%s)\n", i + 1, list[i].name, list[i].email);
    }
}

int main() {
    // Initialize the mailing list
    MailingList list[100];
    int size = 0;

    // Add some emails to the list
    add_email(list, size, "John Doe", "johndoe@example.com");
    add_email(list, size, "Jane Doe", "janedoe@example.com");
    add_email(list, size, "Bob Smith", "bobsmith@example.com");

    // Remove an email from the list
    remove_email(list, size, "Jane Doe");

    // Display the mailing list
    display_mailing_list(list, size);

    return 0;
}