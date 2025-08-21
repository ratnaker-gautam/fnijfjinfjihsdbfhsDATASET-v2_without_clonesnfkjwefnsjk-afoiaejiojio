//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAMES 20
#define MAX_NUMBERS 20

typedef struct {
    char name[20];
    char number[20];
} contact_t;

contact_t contacts[MAX_NAMES];
int nContacts = 0;

int main() {
    printf("Welcome to the Phone Book!\n");

    // Loop until the user wants to exit
    while (1) {
        printf("\nEnter 'q' to quit or enter a name to add or view a contact:\n");
        char input[100];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

        // Add a new contact
        if (strncmp(input, "add", 3) == 0) {
            int num_contacts = nContacts + 1;

            printf("Enter the name: ");
            fgets(contacts[num_contacts].name, sizeof(contacts[num_contacts].name), stdin);
            contacts[num_contacts].name[strcspn(contacts[num_contacts].name, "\n")] = '\0'; // Remove trailing newline

            printf("Enter the number: ");
            fgets(contacts[num_contacts].number, sizeof(contacts[num_contacts].number), stdin);
            contacts[num_contacts].number[strcspn(contacts[num_contacts].number, "\n")] = '\0'; // Remove trailing newline

            printf("\nContact added successfully.\n");
        }
        // View an existing contact
        else if (strncmp(input, "view", 4) == 0) {
            int contact_index = nContacts + 1;

            if (contact_index <= nContacts) {
                printf("Contact %d: %s - %s\n", contact_index, contacts[contact_index].name, contacts[contact_index].number);
            }
            else {
                printf("Contact not found.\n");
            }
        }
        // Exit the program
        else if (strncmp(input, "q", 1) == 0) {
            break;
        }
        else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}