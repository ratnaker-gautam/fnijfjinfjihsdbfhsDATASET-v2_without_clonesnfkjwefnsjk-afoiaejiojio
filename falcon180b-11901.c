//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[15];
} Contact;

int main() {
    int choice, i;
    char search_name[50];
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;

    // Initialize contacts array with empty entries
    for (i = 0; i < MAX_CONTACTS; i++) {
        strcpy(contacts[i].name, "");
        strcpy(contacts[i].phone, "");
    }

    while (1) {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Display All Contacts\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter contact name: ");
                scanf("%s", contacts[num_contacts].name);
                printf("Enter contact phone number: ");
                scanf("%s", contacts[num_contacts].phone);
                num_contacts++;
                printf("\nContact added successfully!\n");
                break;

            case 2:
                printf("Enter contact name to search: ");
                scanf("%s", search_name);

                for (i = 0; i < num_contacts; i++) {
                    if (strcmp(contacts[i].name, search_name) == 0) {
                        printf("\nContact found:\n");
                        printf("Name: %s\n", contacts[i].name);
                        printf("Phone: %s\n", contacts[i].phone);
                        break;
                    }
                }

                if (i == num_contacts) {
                    printf("\nContact not found.\n");
                }
                break;

            case 3:
                printf("\nAll Contacts:\n");
                for (i = 0; i < num_contacts; i++) {
                    printf("Name: %s\n", contacts[i].name);
                    printf("Phone: %s\n", contacts[i].phone);
                }
                break;

            case 4:
                printf("\nExiting program...\n");
                exit(0);

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}