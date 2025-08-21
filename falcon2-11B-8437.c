//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* email;
    int status;
} ListEntry;

// Hash table for storing email addresses and their membership status
ListEntry* table[100];
int num_entries = 0;

// Function to add an email address to the mailing list
void add_to_list(char* email, int status) {
    ListEntry entry = {.email = email,.status = status};

    // Find an empty slot in the hash table
    int index = hash_func(email) % 100;
    for (int i = 0; i < num_entries; i++) {
        if (table[index] == NULL) {
            table[index] = &entry;
            num_entries++;
            return;
        }
        index = (index + 1) % 100;
    }

    // Hash table is full, can't add any more email addresses
    fprintf(stderr, "Error: Hash table is full, can't add email address\n");
    exit(1);
}

// Function to remove an email address from the mailing list
void remove_from_list(char* email) {
    int index = hash_func(email) % 100;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(table[index]->email, email) == 0) {
            table[index] = table[--num_entries];
            return;
        }
        index = (index + 1) % 100;
    }

    // Email address not found, can't remove it
    fprintf(stderr, "Error: Email address not found, can't remove it\n");
    exit(1);
}

// Function to print the current mailing list
void print_list() {
    printf("Current mailing list:\n");
    for (int i = 0; i < num_entries; i++) {
        if (table[i] == NULL) {
            continue;
        }
        printf("Email: %s, Status: %d\n", table[i]->email, table[i]->status);
    }
}

// Hash function for email addresses
int hash_func(const char* email) {
    int sum = 0;
    int len = strlen(email);
    for (int i = 0; i < len; i++) {
        sum += (int)email[i];
    }
    return sum;
}

// Main program
int main() {
    ListEntry entry1 = {.email = "user1@example.com",.status = 1};
    ListEntry entry2 = {.email = "user2@example.com",.status = 0};
    ListEntry entry3 = {.email = "user3@example.com",.status = 1};
    ListEntry entry4 = {.email = "user4@example.com",.status = 0};
    ListEntry entry5 = {.email = "user5@example.com",.status = 1};
    ListEntry entry6 = {.email = "user6@example.com",.status = 0};

    // Add email addresses to the mailing list
    add_to_list("user1@example.com", 1);
    add_to_list("user2@example.com", 0);
    add_to_list("user3@example.com", 1);
    add_to_list("user4@example.com", 0);
    add_to_list("user5@example.com", 1);
    add_to_list("user6@example.com", 0);

    // Print the current mailing list
    printf("Current mailing list:\n");
    print_list();

    // Remove email address from the mailing list
    remove_from_list("user3@example.com");

    // Print the current mailing list again
    printf("Current mailing list:\n");
    print_list();

    // Exit the program
    return 0;
}