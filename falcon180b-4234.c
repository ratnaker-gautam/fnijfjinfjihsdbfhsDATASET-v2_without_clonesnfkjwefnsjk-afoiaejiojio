//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone_number[15];
} Contact;

int main() {
    int choice, contact_index;
    char search_name[50];
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;

    // Initialize the contacts array
    for (int i = 0; i < MAX_CONTACTS; i++) {
        strcpy(contacts[i].name, "");
        strcpy(contacts[i].phone_number, "");
    }

    // Main menu loop
    while (1) {
        printf("\nPhone Book\n");
        printf("1. Add contact\n");
        printf("2. Search contact\n");
        printf("3. Print all contacts\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // Add contact
            printf("Enter the name: ");
            scanf("%s", contacts[num_contacts].name);
            printf("Enter the phone number: ");
            scanf("%s", contacts[num_contacts].phone_number);
            num_contacts++;
            break;

        case 2:
            // Search contact
            printf("Enter the name to search: ");
            scanf("%s", search_name);
            contact_index = -1;

            for (int i = 0; i < num_contacts; i++) {
                if (strcmp(search_name, contacts[i].name) == 0) {
                    contact_index = i;
                    break;
                }
            }

            if (contact_index == -1) {
                printf("Contact not found.\n");
            } else {
                printf("Name: %s\n", contacts[contact_index].name);
                printf("Phone number: %s\n", contacts[contact_index].phone_number);
            }
            break;

        case 3:
            // Print all contacts
            printf("All contacts:\n");
            for (int i = 0; i < num_contacts; i++) {
                printf("Name: %s\n", contacts[i].name);
                printf("Phone number: %s\n", contacts[i].phone_number);
            }
            break;

        case 4:
            // Exit
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}