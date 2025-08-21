//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct MailingList {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

// Function prototypes
void initMailingList(MailingList *list);
void addEmail(MailingList *list, const char *email);
void removeEmail(MailingList *list, const char *email);
void viewEmails(const MailingList *list);
int isEmailInList(const MailingList *list, const char *email);
void clearBuffer();

int main() {
    MailingList list;
    initMailingList(&list);

    int choice;
    char email[EMAIL_LENGTH];

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. View Emails\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer(); // Clear the input buffer

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove trailing newline
                addEmail(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove trailing newline
                removeEmail(&list, email);
                break;
            case 3:
                viewEmails(&list);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initMailingList(MailingList *list) {
    list->count = 0;
}

void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS && !isEmailInList(list, email)) {
        strncpy(list->emails[list->count], email, EMAIL_LENGTH);
        list->count++;
        printf("Email '%s' added successfully.\n", email);
    } else {
        printf("Email '%s' is already in the list or list is full.\n", email);
    }
}

void removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email '%s' removed successfully.\n", email);
            return;
        }
    }
    printf("Email '%s' not found in the list.\n", email);
}

void viewEmails(const MailingList *list) {
    if (list->count == 0) {
        printf("No emails in the list.\n");
    } else {
        printf("Emails in the list:\n");
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->emails[i]);
        }
    }
}

int isEmailInList(const MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            return 1; // Email found
        }
    }
    return 0; // Email not found
}

void clearBuffer() {
    while (getchar() != '\n');
}