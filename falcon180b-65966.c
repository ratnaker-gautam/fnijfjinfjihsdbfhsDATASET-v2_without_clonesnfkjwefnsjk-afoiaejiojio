//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000 // Max number of entries in the phone book

typedef struct {
    char name[51]; // Name of the contact
    char phone[21]; // Phone number of the contact
} Contact;

int main() {
    char choice;
    Contact phoneBook[MAX_ENTRIES]; // Array to store the contacts
    int numEntries = 0; // Number of entries in the phone book

    // Initialize all entries to empty
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phoneBook[i].name, "");
        strcpy(phoneBook[i].phone, "");
    }

    do {
        printf("Phone Book\n");
        printf("1. Add contact\n2. Search contact\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1': // Add contact
            printf("Enter name: ");
            scanf("%s", phoneBook[numEntries].name);
            printf("Enter phone number: ");
            scanf("%s", phoneBook[numEntries].phone);
            numEntries++;
            break;
        case '2': // Search contact
            printf("Enter name to search: ");
            char searchName[51];
            scanf("%s", searchName);

            int found = 0;
            for (int i = 0; i < numEntries; i++) {
                if (strcmp(phoneBook[i].name, searchName) == 0) {
                    printf("Name: %s\nPhone number: %s\n", phoneBook[i].name, phoneBook[i].phone);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Contact not found.\n");
            }
            break;
        case '3': // Exit
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= '3');

    return 0;
}