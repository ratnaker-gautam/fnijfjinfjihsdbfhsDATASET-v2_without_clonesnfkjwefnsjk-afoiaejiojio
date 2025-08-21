//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[30];
    char number[20];
} Contact;

int main() {
    int choice, num_contacts = 0;
    Contact contacts[100];

    while (1) {
        printf("Phone Book Menu\n");
        printf("1. Add a contact\n");
        printf("2. Search for a contact\n");
        printf("3. Delete a contact\n");
        printf("4. Print all contacts\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_contacts == 100) {
                    printf("Phone book is full.\n");
                } else {
                    printf("Enter the name of the contact: ");
                    scanf("%s", contacts[num_contacts].name);
                    printf("Enter the number of the contact: ");
                    scanf("%s", contacts[num_contacts].number);
                    num_contacts++;
                }
                break;
            case 2:
                char search_name[30];
                printf("Enter the name of the contact to search for: ");
                scanf("%s", search_name);
                int found = 0;
                for (int i = 0; i < num_contacts; i++) {
                    if (strcmp(contacts[i].name, search_name) == 0) {
                        printf("Contact found:\n");
                        printf("Name: %s\n", contacts[i].name);
                        printf("Number: %s\n", contacts[i].number);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Contact not found.\n");
                }
                break;
            case 3:
                char delete_name[30];
                printf("Enter the name of the contact to delete: ");
                scanf("%s", delete_name);
                int deleted = 0;
                for (int i = 0; i < num_contacts; i++) {
                    if (strcmp(contacts[i].name, delete_name) == 0) {
                        for (int j = i; j < num_contacts - 1; j++) {
                            contacts[j] = contacts[j + 1];
                        }
                        num_contacts--;
                        deleted = 1;
                        break;
                    }
                }
                if (!deleted) {
                    printf("Contact not found.\n");
                }
                break;
            case 4:
                if (num_contacts == 0) {
                    printf("Phone book is empty.\n");
                } else {
                    printf("Contacts:\n");
                    for (int i = 0; i < num_contacts; i++) {
                        printf("Name: %s\n", contacts[i].name);
                        printf("Number: %s\n", contacts[i].number);
                        printf("\n");
                    }
                }
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}