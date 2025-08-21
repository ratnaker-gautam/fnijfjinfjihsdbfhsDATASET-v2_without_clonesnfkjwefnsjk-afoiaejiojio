//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_PHONE_NUMBER_LENGTH 15
#define MAX_CONTACTS 100

typedef struct contact {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

contact_t contacts[MAX_CONTACTS];
int num_contacts = 0;

void print_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].phone_number);
    }
}

void add_contact(char *name, char *phone_number) {
    if (num_contacts == MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    num_contacts++;
}

void delete_contact(char *name) {
    int index = -1;

    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Contact not found!\n");
        return;
    }

    for (int i = index; i < num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    num_contacts--;
}

int main() {
    char input[100];
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    while (1) {
        printf("Enter a command (add, delete, print, quit): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "add\n") == 0) {
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strlen(name) - 1] = '\0';  // Remove newline character

            printf("Enter phone number: ");
            fgets(phone_number, sizeof(phone_number), stdin);
            phone_number[strlen(phone_number) - 1] = '\0';  // Remove newline character

            add_contact(name, phone_number);
        } else if (strcmp(input, "delete\n") == 0) {
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strlen(name) - 1] = '\0';  // Remove newline character

            delete_contact(name);
        } else if (strcmp(input, "print\n") == 0) {
            print_contacts();
        } else if (strcmp(input, "quit\n") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}