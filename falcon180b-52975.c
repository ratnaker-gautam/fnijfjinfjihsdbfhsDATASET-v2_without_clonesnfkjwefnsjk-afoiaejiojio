//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAILS][50];
    int num_emails;
} Contact;

void add_email(Contact *contact) {
    char input[50];
    printf("Enter email address: ");
    scanf("%s", input);
    strcpy(contact->email[contact->num_emails], input);
    contact->num_emails++;
}

void print_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    printf("Email addresses:\n");
    for (int i = 0; i < contact.num_emails; i++) {
        printf("%s\n", contact.email[i]);
    }
}

void sort_emails(Contact *contact) {
    for (int i = 0; i < contact->num_emails - 1; i++) {
        for (int j = i + 1; j < contact->num_emails; j++) {
            if (strcmp(contact->email[i], contact->email[j]) > 0) {
                char temp[50];
                strcpy(temp, contact->email[i]);
                strcpy(contact->email[i], contact->email[j]);
                strcpy(contact->email[j], temp);
            }
        }
    }
}

int main() {
    Contact contact;
    strcpy(contact.name, "");
    contact.num_emails = 0;

    while (1) {
        printf("1. Add email\n2. Print contact\n3. Sort emails\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_email(&contact);
                break;
            case 2:
                print_contact(contact);
                break;
            case 3:
                sort_emails(&contact);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}