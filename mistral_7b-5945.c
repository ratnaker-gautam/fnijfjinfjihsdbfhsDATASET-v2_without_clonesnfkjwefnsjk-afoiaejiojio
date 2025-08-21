//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h> // for alloca()

// Node structure for subscribers
typedef struct subscriber_t {
    char name[50];
    char email[100];
    struct subscriber_t *next;
} subscriber_t;

// Global variables
subscriber_t *mailing_list = NULL;
int num_subscribers = 0;

// Function to allocate memory for a new subscriber node
subscriber_t* new_subscriber(const char *name, const char *email) {
    subscriber_t *new_node = (subscriber_t *) alloca(sizeof(subscriber_t));
    strcpy(new_node->name, name);
    strcpy(new_node->email, email);
    new_node->next = NULL;
    return new_node;
}

// Function to add a new subscriber to the mailing list
void add_subscriber(const char *name, const char *email) {
    subscriber_t *new_node = new_subscriber(name, email);
    if (!mailing_list) {
        mailing_list = new_node;
    } else {
        subscriber_t *current = mailing_list;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    num_subscribers++;
}

// Function to remove a subscriber by name from the mailing list
void remove_subscriber(const char *name) {
    subscriber_t *current = mailing_list;
    subscriber_t *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (previous == NULL) {
                mailing_list = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            num_subscribers--;
            break;
        }
        previous = current;
        current = current->next;
    }
}

// Function to display the current mailing list
void display_mailing_list() {
    subscriber_t *current = mailing_list;
    printf("Mailing List (%d subscribers):\n", num_subscribers);

    while (current != NULL) {
        printf("%s (%s)\n", current->name, current->email);
        current = current->next;
    }
}

// Main function
int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");
    add_subscriber("Bob Smith", "bob.smith@example.com");

    display_mailing_list();

    remove_subscriber("Jane Doe");

    display_mailing_list();

    return 0;
}