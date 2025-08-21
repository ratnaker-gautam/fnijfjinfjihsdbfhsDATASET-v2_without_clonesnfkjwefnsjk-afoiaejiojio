//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a subscriber
typedef struct Subscriber {
    char email[100];
    struct Subscriber* next;
} Subscriber;

// Structure for a mailing list
typedef struct MailingList {
    char name[100];
    Subscriber* head;
} MailingList;

// Function prototypes
MailingList* create_mailing_list(char* name);
void add_subscriber(MailingList* list, char* email);
void print_subscribers(MailingList* list);
void delete_subscriber(MailingList* list, char* email);
void free_mailing_list(MailingList* list);

// Main mathematical style program begins
int main() {
    // Initialize Mailing List
    char list_name[100] = "Math Wizards Mailing List";
    MailingList* math_list = create_mailing_list(list_name);
    
    // Add Subscribers
    add_subscriber(math_list, "einstein@theory.com");
    add_subscriber(math_list, "newton@gravity.com");
    add_subscriber(math_list, "curie@radioactive.com");
    add_subscriber(math_list, "turing@ai.com");
    
    // Print current subscribers
    printf("Current Subscribers of %s:\n", math_list->name);
    print_subscribers(math_list);
    
    // Delete a subscriber
    printf("\nDeleting einstein@theory.com...\n");
    delete_subscriber(math_list, "einstein@theory.com");
    
    // Print current subscribers again
    printf("Updated Subscribers of %s:\n", math_list->name);
    print_subscribers(math_list);
    
    // Free allocated memory
    free_mailing_list(math_list);
    
    return 0;
}

// Create a new mailing list with a given name
MailingList* create_mailing_list(char* name) {
    MailingList* list = (MailingList*)malloc(sizeof(MailingList));
    if (list == NULL) {
        fprintf(stderr, "Memory allocation failed for mailing list.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(list->name, name);
    list->head = NULL;
    return list;
}

// Add a new subscriber to the mailing list
void add_subscriber(MailingList* list, char* email) {
    Subscriber* new_subscriber = (Subscriber*)malloc(sizeof(Subscriber));
    if (new_subscriber == NULL) {
        fprintf(stderr, "Memory allocation failed for subscriber.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(new_subscriber->email, email);
    new_subscriber->next = list->head;
    list->head = new_subscriber;
}

// Print all subscribers of the mailing list
void print_subscribers(MailingList* list) {
    Subscriber* current = list->head;
    if (current == NULL) {
        printf("No subscribers in this mailing list.\n");
        return;
    }
    while (current != NULL) {
        printf("- %s\n", current->email);
        current = current->next;
    }
}

// Delete a subscriber from the mailing list by email
void delete_subscriber(MailingList* list, char* email) {
    Subscriber* current = list->head;
    Subscriber* previous = NULL;
    
    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list->head = current->next; // Remove head
            } else {
                previous->next = current->next; // Bypass the current subscriber
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
    printf("Subscriber with email %s not found.\n", email);
}

// Free allocated memory for the mailing list
void free_mailing_list(MailingList* list) {
    Subscriber* current = list->head;
    Subscriber* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}