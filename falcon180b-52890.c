//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 1000
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 15

typedef struct contact {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Contact;

int main() {
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;
    char input[100];
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
    char search_name[MAX_NAME_LEN];
    int found = 0;

    // Initialize all contacts to empty
    for (int i = 0; i < MAX_CONTACTS; i++) {
        strcpy(contacts[i].name, "");
        strcpy(contacts[i].number, "");
    }

    while (1) {
        printf("Enter command (add/search/exit): ");
        scanf("%s", input);

        if (strcmp(input, "add") == 0) {
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter number: ");
            scanf("%s", number);

            for (int i = 0; i < num_contacts; i++) {
                if (strcmp(contacts[i].name, name) == 0) {
                    printf("Contact already exists.\n");
                    break;
                }
            }

            if (num_contacts >= MAX_CONTACTS) {
                printf("Phone book is full.\n");
            } else {
                strcpy(contacts[num_contacts].name, name);
                strcpy(contacts[num_contacts].number, number);
                num_contacts++;
            }

        } else if (strcmp(input, "search") == 0) {
            printf("Enter name to search: ");
            scanf("%s", search_name);

            found = 0;
            for (int i = 0; i < num_contacts; i++) {
                if (strcmp(contacts[i].name, search_name) == 0) {
                    printf("Name: %s\nNumber: %s\n", contacts[i].name, contacts[i].number);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Contact not found.\n");
            }

        } else if (strcmp(input, "exit") == 0) {
            break;

        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}