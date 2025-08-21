//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The ultimate mailing list manager.
// Disclaimer: Use at your own risk. May contain nuts.

// Data structures
typedef struct email_address {
    char* address;
    struct email_address* next;
} email_address;

typedef struct mailing_list {
    char* name;
    email_address* head;
    email_address* tail;
} mailing_list;

// Functions
mailing_list* create_mailing_list(char* name);
void add_email_address(mailing_list* list, char* address);
void remove_email_address(mailing_list* list, char* address);
void send_email(mailing_list* list, char* subject, char* body);
void print_mailing_list(mailing_list* list);

// Main function
int main(int argc, char* argv[]) {
    // Create a new mailing list.
    mailing_list* list = create_mailing_list("My Super Secret Mailing List");

    // Add some email addresses to the list.
    add_email_address(list, "johndoe@example.com");
    add_email_address(list, "janedoe@example.com");
    add_email_address(list, "johndoe2@example.com");

    // Remove an email address from the list.
    remove_email_address(list, "johndoe2@example.com");

    // Send an email to the list.
    send_email(list, "Important Update", "This is an important update for all members of the mailing list.");

    // Print the mailing list.
    print_mailing_list(list);

    // Free the memory used by the mailing list.
    free_mailing_list(list);

    return 0;
}

// Function definitions
mailing_list* create_mailing_list(char* name) {
    mailing_list* list = malloc(sizeof(mailing_list));
    list->name = strdup(name);
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void add_email_address(mailing_list* list, char* address) {
    email_address* new_address = malloc(sizeof(email_address));
    new_address->address = strdup(address);
    new_address->next = NULL;

    if (list->head == NULL) {
        list->head = new_address;
        list->tail = new_address;
    } else {
        list->tail->next = new_address;
        list->tail = new_address;
    }
}

void remove_email_address(mailing_list* list, char* address) {
    email_address* current = list->head;
    email_address* previous = NULL;

    while (current != NULL) {
        if (strcmp(current->address, address) == 0) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }

            if (current == list->tail) {
                list->tail = previous;
            }

            free(current->address);
            free(current);
            break;
        }

        previous = current;
        current = current->next;
    }
}

void send_email(mailing_list* list, char* subject, char* body) {
    email_address* current = list->head;

    while (current != NULL) {
        // Send the email to the current email address.
        printf("Sending email to %s\n", current->address);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n", body);

        current = current->next;
    }
}

void print_mailing_list(mailing_list* list) {
    email_address* current = list->head;

    printf("Mailing list: %s\n", list->name);

    while (current != NULL) {
        printf("Email address: %s\n", current->address);
        current = current->next;
    }
}

void free_mailing_list(mailing_list* list) {
    email_address* current = list->head;

    while (current != NULL) {
        email_address* next = current->next;
        free(current->address);
        free(current);
        current = next;
    }

    free(list->name);
    free(list);
}