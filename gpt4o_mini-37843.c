//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct MailingList {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initialize(MailingList *ml) {
    ml->count = 0;
    printf("Thank you for using the Mailing List Manager. Ready to manage your contacts!\n");
}

void add_email(MailingList *ml, const char *email) {
    if (ml->count < MAX_EMAILS) {
        strcpy(ml->emails[ml->count], email);
        ml->count++;
        printf("Gratefully added: %s\n", email);
    } else {
        printf("Sorry, the mailing list is full! Unable to add: %s\n", email);
    }
}

void remove_email(MailingList *ml, const char *email) {
    for (int i = 0; i < ml->count; i++) {
        if (strcmp(ml->emails[i], email) == 0) {
            // Move last email to current position
            strcpy(ml->emails[i], ml->emails[ml->count - 1]);
            ml->count--;
            printf("Successfully removed: %s\n", email);
            return;
        }
    }
    printf("Could not find: %s in the mailing list.\n", email);
}

void display_emails(const MailingList *ml) {
    if (ml->count == 0) {
        printf("The mailing list is currently empty. No emails to display.\n");
        return;
    }
    printf("Here are the emails in your mailing list:\n");
    for (int i = 0; i < ml->count; i++) {
        printf("%d. %s\n", i + 1, ml->emails[i]);
    }
}

void clean_up(MailingList *ml) {
    printf("Thank you for utilizing the Mailing List Manager. It was a pleasure serving you!\n");
    // The MailingList doesn't require further cleanup as we are using stack memory.
}

int main() {
    MailingList mailingList;
    initialize(&mailingList);

    int choice;
    char email[EMAIL_LENGTH];

    while (1) {
        printf("\nMenu:\n");
        printf("1. Add email\n");
        printf("2. Remove email\n");
        printf("3. Display all emails\n");
        printf("4. Exit\n");
        printf("Please enter your choice (1-4): ");
        scanf("%d", &choice);
        getchar(); // clear the newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove the newline character
                add_email(&mailingList, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove the newline character
                remove_email(&mailingList, email);
                break;
            case 3:
                display_emails(&mailingList);
                break;
            case 4:
                clean_up(&mailingList);
                return 0;
            default:
                printf("Invalid choice! Please choose between 1 and 4.\n");
        }
    }
    return 0;
}