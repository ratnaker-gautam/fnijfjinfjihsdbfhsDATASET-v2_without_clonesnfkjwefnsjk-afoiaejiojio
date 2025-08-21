//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000 // Maximum number of entries in the phone book

typedef struct {
    char name[50]; // Name of the contact
    char phone_number[20]; // Phone number of the contact
} Contact;

int main() {
    Contact phone_book[MAX_ENTRIES]; // The phone book
    int num_entries = 0; // Number of entries in the phone book
    char choice; // User choice for menu options
    int i; // Loop variable

    // Initialize the phone book
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }

    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add a contact\n");
        printf("2. Search for a contact\n");
        printf("3. Print all contacts\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                // Add a contact
                printf("Enter the name of the contact: ");
                scanf(" %s", phone_book[num_entries].name);
                printf("Enter the phone number of the contact: ");
                scanf(" %s", phone_book[num_entries].phone_number);
                num_entries++;
                break;

            case '2':
                // Search for a contact
                printf("Enter the name of the contact to search for: ");
                scanf(" %s", phone_book[0].name);
                for (i = 1; i <= num_entries; i++) {
                    if (strcmp(phone_book[i].name, phone_book[0].name) == 0) {
                        printf("Found contact:\n");
                        printf("Name: %s\n", phone_book[i].name);
                        printf("Phone number: %s\n", phone_book[i].phone_number);
                    }
                }
                break;

            case '3':
                // Print all contacts
                for (i = 0; i < num_entries; i++) {
                    printf("Name: %s\n", phone_book[i].name);
                    printf("Phone number: %s\n", phone_book[i].phone_number);
                }
                break;

            case '4':
                // Exit
                printf("Exiting...\n");
                break;

            default:
                // Invalid choice
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= '4');

    return 0;
}