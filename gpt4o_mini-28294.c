//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct EmailList {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} EmailList;

void initializeList(EmailList *list) {
    list->count = 0;
}

int addEmail(EmailList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("Email list is full! Cannot add more emails.\n");
        return -1;
    }
    strcpy(list->emails[list->count], email);
    list->count++;
    printf("Email added: %s\n", email);
    return 0;
}

int removeEmail(EmailList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email removed: %s\n", email);
            return 0;
        }
    }
    printf("Email not found: %s\n", email);
    return -1;
}

void printEmails(EmailList *list) {
    printf("Current email list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void clearList(EmailList *list) {
    list->count = 0;
    printf("Cleared all emails from the list.\n");
}

int main() {
    EmailList myList;
    initializeList(&myList);

    int choice;
    char email[EMAIL_LENGTH];

    do {
        printf("\nEmail List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. List Emails\n");
        printf("4. Clear List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                scanf("%s", email);
                addEmail(&myList, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                scanf("%s", email);
                removeEmail(&myList, email);
                break;
            case 3:
                printEmails(&myList);
                break;
            case 4:
                clearList(&myList);
                break;
            case 5:
                printf("Exiting... ");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}