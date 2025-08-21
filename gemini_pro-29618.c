//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_NUM_LEN 16
#define MAX_CONTACTS 100

typedef struct contact {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
} contact;

contact contacts[MAX_CONTACTS];
int num_contacts = 0;

int main() {
    // Initialize the phone book
    for (int i = 0; i < MAX_CONTACTS; i++) {
        contacts[i].name[0] = '\0';
        contacts[i].number[0] = '\0';
    }

    // Add some example contacts
    strcpy(contacts[0].name, "John Doe");
    strcpy(contacts[0].number, "555-123-4567");

    strcpy(contacts[1].name, "Jane Smith");
    strcpy(contacts[1].number, "555-234-5678");

    // Get the user's input
    char input[100];
    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        // Parse the input
        char *command = strtok(input, " ");
        char *arg1 = strtok(NULL, " ");
        char *arg2 = strtok(NULL, " ");

        // Execute the command
        if (strcmp(command, "add") == 0) {
            if (num_contacts < MAX_CONTACTS) {
                strcpy(contacts[num_contacts].name, arg1);
                strcpy(contacts[num_contacts].number, arg2);
                num_contacts++;
                printf("Contact added.\n");
            } else {
                printf("Phone book is full.\n");
            }
        } else if (strcmp(command, "delete") == 0) {
            int index = atoi(arg1);
            if (index >= 0 && index < num_contacts) {
                for (int i = index; i < num_contacts - 1; i++) {
                    strcpy(contacts[i].name, contacts[i + 1].name);
                    strcpy(contacts[i].number, contacts[i + 1].number);
                }
                num_contacts--;
                printf("Contact deleted.\n");
            } else {
                printf("Invalid contact index.\n");
            }
        } else if (strcmp(command, "search") == 0) {
            int found = 0;
            for (int i = 0; i < num_contacts; i++) {
                if (strcmp(contacts[i].name, arg1) == 0) {
                    printf("%s: %s\n", contacts[i].name, contacts[i].number);
                    found = 1;
                }
            }
            if (!found) {
                printf("Contact not found.\n");
            }
        } else if (strcmp(command, "list") == 0) {
            for (int i = 0; i < num_contacts; i++) {
                printf("%s: %s\n", contacts[i].name, contacts[i].number);
            }
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}