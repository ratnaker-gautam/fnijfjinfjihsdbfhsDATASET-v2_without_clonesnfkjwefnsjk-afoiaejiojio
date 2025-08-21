//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: energetic
/*
 * Mailing List Manager
 *
 * This program allows users to manage a mailing list of email addresses.
 * It provides the ability to add, remove, and display the list of email addresses.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100

typedef struct {
    char email[50];
} Email;

int main() {
    Email emails[MAX_EMAILS];
    int num_emails = 0;

    printf("Welcome to the mailing list manager!\n");
    printf("What would you like to do?\n");
    printf("1. Add an email address\n");
    printf("2. Remove an email address\n");
    printf("3. Display the list of email addresses\n");
    printf("4. Quit\n");

    while (1) {
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_email(emails, &num_emails);
                break;
            case 2:
                remove_email(emails, &num_emails);
                break;
            case 3:
                display_emails(emails, num_emails);
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}

void add_email(Email *emails, int *num_emails) {
    printf("Enter the email address to add: ");
    scanf("%s", emails[*num_emails].email);
    (*num_emails)++;
}

void remove_email(Email *emails, int *num_emails) {
    int index;
    printf("Enter the index of the email address to remove: ");
    scanf("%d", &index);

    if (index < 0 || index >= *num_emails) {
        printf("Invalid index.\n");
        return;
    }

    for (int i = index; i < *num_emails - 1; i++) {
        emails[i] = emails[i + 1];
    }

    (*num_emails)--;
}

void display_emails(Email *emails, int num_emails) {
    printf("Email addresses: \n");
    for (int i = 0; i < num_emails; i++) {
        printf("%d: %s\n", i, emails[i].email);
    }
}