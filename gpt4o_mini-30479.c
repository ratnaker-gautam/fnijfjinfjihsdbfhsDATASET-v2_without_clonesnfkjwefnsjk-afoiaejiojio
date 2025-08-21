//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 50

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initMailingList(MailingList *list) {
    list->count = 0;
}

void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strcpy(list->emails[list->count], email);
        list->count++;
        printf("Email '%s' added to the mailing list.\n", email);
    } else {
        printf("Mailing list is full! Cannot add more emails.\n");
    }
}

void removeEmail(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            found = 1;
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email '%s' removed from the mailing list.\n", email);
            break;
        }
    }
    if (!found) {
        printf("Email '%s' not found in the mailing list.\n", email);
    }
}

void displayEmails(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Current mailing list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

int main() {
    MailingList list;
    initMailingList(&list);
    char choice;
    char email[EMAIL_LENGTH];

    printf("Welcome to the Retro Mailing List Manager!\n");

    do {
        printf("\nChoose an option:\n");
        printf("a: Add email\n");
        printf("r: Remove email\n");
        printf("d: Display emails\n");
        printf("q: Quit\n");
        printf("Your choice: ");
        choice = getchar();
        getchar(); // Consume the newline character

        switch (choice) {
            case 'a':
                printf("Enter email to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                addEmail(&list, email);
                break;

            case 'r':
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                removeEmail(&list, email);
                break;

            case 'd':
                displayEmails(&list);
                break;

            case 'q':
                printf("Quitting the mailing list manager. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please select a valid option.\n");
                break;
        }

    } while (choice != 'q');

    return 0;
}