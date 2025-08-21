//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 20

// Define a struct to hold the name and phone number
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} contact_t;

// Define an array to store all the contacts
contact_t contacts[10];

// Function to read the contact information from the user
void read_contacts() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Enter name: ");
        fgets(contacts[i].name, MAX_NAME_LEN, stdin);
        printf("Enter phone: ");
        fgets(contacts[i].phone, MAX_PHONE_LEN, stdin);
    }
}

// Function to print all the contacts in a happy style
void print_contacts() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Yay! Here's contact #%d:\n", i + 1);
        printf("Name: %s\n", contacts[i].name);
        printf("Phone: %s\n", contacts[i].phone);
        printf("\n");
    }
}

int main() {
    // Initialize the array with some default values
    for (int i = 0; i < 10; i++) {
        strcpy(contacts[i].name, "Default Name");
        strcpy(contacts[i].phone, "1234567890");
    }

    // Read the contact information from the user
    read_contacts();

    // Print all the contacts in a happy style
    print_contacts();

    return 0;
}