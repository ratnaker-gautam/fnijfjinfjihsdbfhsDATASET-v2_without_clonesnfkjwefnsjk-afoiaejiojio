//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone_number[20];
    char email[50];
} contact;

// Create a phone book
contact phone_book[MAX_CONTACTS];

// Initialize the phone book
void initialize_phone_book() {
    for (int i = 0; i < MAX_CONTACTS; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
        strcpy(phone_book[i].email, "");
    }
}

// Add a contact to the phone book
void add_contact(char *name, char *phone_number, char *email) {
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, "") == 0) {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            strcpy(phone_book[i].email, email);
            break;
        }
    }
}

// Find a contact in the phone book
contact *find_contact(char *name) {
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Print the phone book
void print_phone_book() {
    printf("Here's your phone book:\n");
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, "") != 0) {
            printf("%s\n", phone_book[i].name);
            printf("%s\n", phone_book[i].phone_number);
            printf("%s\n", phone_book[i].email);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the phone book
    initialize_phone_book();

    // Add some contacts to the phone book
    add_contact("Alice", "123-456-7890", "alice@example.com");
    add_contact("Bob", "234-567-8901", "bob@example.com");
    add_contact("Carol", "345-678-9012", "carol@example.com");

    // Print the phone book
    print_phone_book();

    return 0;
}