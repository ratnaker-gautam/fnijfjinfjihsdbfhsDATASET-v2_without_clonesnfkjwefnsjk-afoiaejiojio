//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 30
#define MAX_PHONE_LEN 15
#define MAX_ADDRESS_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
} Contact;

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    printf("Welcome to the Contact Manager!\n");
    printf("Please enter a command (add, remove, list, search): ");
    char command[20];
    fgets(command, sizeof(command), stdin);

    if (strcmp(command, "add") == 0) {
        printf("Enter the contact's name: ");
        fgets(contacts[num_contacts].name, sizeof(contacts[num_contacts].name), stdin);
        printf("Enter the contact's phone number: ");
        fgets(contacts[num_contacts].phone, sizeof(contacts[num_contacts].phone), stdin);
        printf("Enter the contact's address: ");
        fgets(contacts[num_contacts].address, sizeof(contacts[num_contacts].address), stdin);
        num_contacts++;
    } else if (strcmp(command, "remove") == 0) {
        printf("Enter the contact's name: ");
        fgets(contacts[num_contacts].name, sizeof(contacts[num_contacts].name), stdin);
        for (int i = 0; i < num_contacts; i++) {
            if (strcmp(contacts[i].name, contacts[num_contacts].name) == 0) {
                for (int j = i; j < num_contacts - 1; j++) {
                    contacts[j] = contacts[j + 1];
                }
                num_contacts--;
                break;
            }
        }
    } else if (strcmp(command, "list") == 0) {
        for (int i = 0; i < num_contacts; i++) {
            printf("Contact %d: %s\n", i + 1, contacts[i].name);
            printf("Phone: %s\n", contacts[i].phone);
            printf("Address: %s\n", contacts[i].address);
            printf("\n");
        }
    } else if (strcmp(command, "search") == 0) {
        printf("Enter the contact's name: ");
        fgets(contacts[num_contacts].name, sizeof(contacts[num_contacts].name), stdin);
        for (int i = 0; i < num_contacts; i++) {
            if (strcmp(contacts[i].name, contacts[num_contacts].name) == 0) {
                printf("Contact found: %s\n", contacts[i].name);
                printf("Phone: %s\n", contacts[i].phone);
                printf("Address: %s\n", contacts[i].address);
                break;
            }
        }
    } else {
        printf("Invalid command.\n");
    }

    return 0;
}