//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: thoughtful
// A Phone Book Program with a Creative Twist

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 25
#define MAX_PHONE_LEN 20

// Structure to store contact information
struct contact {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

// Function to read contact information from the user
void read_contact(struct contact *contact) {
    printf("Enter name: ");
    fgets(contact->name, MAX_NAME_LEN, stdin);
    contact->name[strcspn(contact->name, "\n")] = 0; // Remove newline character

    printf("Enter phone number: ");
    fgets(contact->phone, MAX_PHONE_LEN, stdin);
    contact->phone[strcspn(contact->phone, "\n")] = 0; // Remove newline character
}

// Function to display contact information in a creative way
void display_contact(struct contact contact) {
    printf("----------\n");
    printf("Name: %s\n", contact.name);
    printf("Phone: %s\n", contact.phone);
    printf("----------\n\n");
}

int main() {
    // Create an array to store contact information
    struct contact contacts[5];

    // Read contact information for each slot in the array
    for (int i = 0; i < 5; i++) {
        read_contact(&contacts[i]);
    }

    // Display contact information in a creative way
    for (int i = 0; i < 5; i++) {
        display_contact(contacts[i]);
    }

    return 0;
}