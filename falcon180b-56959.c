//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_NUMBERS_PER_CONTACT 5
#define MAX_CONTACTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_numbers;
    char numbers[MAX_NUMBERS_PER_CONTACT][15];
} Contact;

void add_contact(Contact* contacts, int num_contacts) {
    printf("Enter name: ");
    scanf("%s", contacts[num_contacts].name);
    printf("Enter number of phone numbers: ");
    scanf("%d", &contacts[num_contacts].num_numbers);
    for (int i = 0; i < contacts[num_contacts].num_numbers; i++) {
        printf("Enter phone number %d: ", i+1);
        scanf("%s", contacts[num_contacts].numbers[i]);
    }
}

void display_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    printf("Number of phone numbers: %d\n", contact.num_numbers);
    for (int i = 0; i < contact.num_numbers; i++) {
        printf("Phone number %d: %s\n", i+1, contact.numbers[i]);
    }
}

void display_all_contacts(Contact* contacts, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        display_contact(contacts[i]);
        printf("\n");
    }
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;

    while (num_contacts < MAX_CONTACTS) {
        printf("\nEnter 1 to add a contact, 2 to display all contacts, or 0 to exit: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_contact(contacts, num_contacts);
            num_contacts++;
            break;
        case 2:
            display_all_contacts(contacts, num_contacts);
            break;
        case 0:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}