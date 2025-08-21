//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LIST_SIZE 100
#define MAX_NAME_SIZE 50

typedef struct {
    char name[MAX_NAME_SIZE];
    char email[MAX_NAME_SIZE];
} Contact;

typedef struct {
    Contact contacts[MAX_LIST_SIZE];
    int size;
} MailingList;

void initialize_list(MailingList* list) {
    list->size = 0;
}

int add_contact(MailingList* list, char* name, char* email) {
    if (list->size >= MAX_LIST_SIZE) {
        printf("List is full. Cannot add contact.\n");
        return -1;
    }

    strcpy(list->contacts[list->size].name, name);
    strcpy(list->contacts[list->size].email, email);
    list->size++;

    printf("Contact added successfully.\n");
    return 0;
}

int remove_contact(MailingList* list, char* email) {
    int i;

    for (i = 0; i < list->size; i++) {
        if (strcmp(list->contacts[i].email, email) == 0) {
            memset(&list->contacts[i], 0, sizeof(Contact));
            list->size--;

            printf("Contact removed successfully.\n");
            return 0;
        }
    }

    printf("Contact not found.\n");
    return -1;
}

int display_list(MailingList* list) {
    int i;

    if (list->size == 0) {
        printf("List is empty.\n");
        return -1;
    }

    printf("Name\tEmail\n");

    for (i = 0; i < list->size; i++) {
        printf("%s\t%s\n", list->contacts[i].name, list->contacts[i].email);
    }

    return 0;
}

int main() {
    MailingList list;
    int choice, result;

    initialize_list(&list);

    while (1) {
        printf("1. Add contact\n");
        printf("2. Remove contact\n");
        printf("3. Display list\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter name: ");
            scanf("%s", list.contacts[list.size].name);

            printf("Enter email: ");
            scanf("%s", list.contacts[list.size].email);

            result = add_contact(&list, list.contacts[list.size].name, list.contacts[list.size].email);
            break;

        case 2:
            printf("Enter email: ");
            scanf("%s", list.contacts[list.size-1].email);

            result = remove_contact(&list, list.contacts[list.size-1].email);
            break;

        case 3:
            result = display_list(&list);
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}