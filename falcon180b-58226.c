//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 1000

typedef struct {
    char name[100];
    char number[20];
} contact_t;

contact_t contacts[MAX_CONTACTS];
int num_contacts = 0;

void add_contact() {
    printf("Enter name: ");
    scanf("%s", contacts[num_contacts].name);

    printf("Enter phone number: ");
    scanf("%s", contacts[num_contacts].number);

    num_contacts++;
}

void remove_contact() {
    int index;

    printf("Enter index of contact to remove: ");
    scanf("%d", &index);

    if (index >= 0 && index < num_contacts) {
        for (int i = index; i < num_contacts - 1; i++) {
            strcpy(contacts[i].name, contacts[i+1].name);
            strcpy(contacts[i].number, contacts[i+1].number);
        }
        num_contacts--;
    } else {
        printf("Invalid index.\n");
    }
}

void search_contact() {
    char name[100];

    printf("Enter name to search: ");
    scanf("%s", name);

    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Name: %s\nPhone number: %s\n", contacts[i].name, contacts[i].number);
        }
    }
}

void display_all_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\nPhone number: %s\n", contacts[i].name, contacts[i].number);
    }
}

int main() {
    int choice;

    printf("Cyberpunk Phone Book\n");

    while (1) {
        printf("\n1. Add contact\n2. Remove contact\n3. Search contact\n4. Display all contacts\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                remove_contact();
                break;
            case 3:
                search_contact();
                break;
            case 4:
                display_all_contacts();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}