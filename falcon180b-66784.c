//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAILS][50];
    int num_emails;
} contact;

void add_email(contact* c, char* email) {
    if (c->num_emails >= MAX_EMAILS) {
        printf("Error: contact has too many emails\n");
        return;
    }
    strcpy(c->email[c->num_emails], email);
    c->num_emails++;
}

void print_contact(contact c) {
    printf("Name: %s\n", c.name);
    printf("Emails:\n");
    for (int i = 0; i < c.num_emails; i++) {
        printf("%s\n", c.email[i]);
    }
}

int main() {
    contact contacts[10];
    char name[MAX_NAME_LEN];
    char email[50];

    printf("Enter name: ");
    scanf("%s", name);

    printf("Enter emails:\n");
    while (1) {
        printf("Email: ");
        scanf("%s", email);
        add_email(&contacts[0], email);
        printf("Add another email? (y/n): ");
        char choice;
        scanf("%c", &choice);
        if (choice == 'n') {
            break;
        }
    }

    printf("Contacts:\n");
    for (int i = 0; i < 10; i++) {
        print_contact(contacts[i]);
    }

    return 0;
}