//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 100

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

// Function prototypes
void addEmail(MailingList *list);
void removeEmail(MailingList *list);
void displayEmails(const MailingList *list);
void showMenu();

int main() {
    MailingList list = {.count = 0};
    int choice;

    do {
        showMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after the number
        
        switch (choice) {
            case 1:
                addEmail(&list);
                break;
            case 2:
                removeEmail(&list);
                break;
            case 3:
                displayEmails(&list);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void showMenu() {
    printf("\n=== Mailing List Manager ===\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Exit\n");
}

void addEmail(MailingList *list) {
    if (list->count < MAX_EMAILS) {
        printf("Enter email to add: ");
        fgets(list->emails[list->count], EMAIL_LENGTH, stdin);
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0; // Remove newline
        list->count++;
        printf("Email added successfully!\n");
    } else {
        printf("Mailing list is full. Cannot add more emails.\n");
    }
}

void removeEmail(MailingList *list) {
    char email[EMAIL_LENGTH];
    printf("Enter email to remove: ");
    fgets(email, EMAIL_LENGTH, stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Move all subsequent emails one position up
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email removed successfully!\n");
            return;
        }
    }
    printf("Email not found in the list.\n");
}

void displayEmails(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
    } else {
        printf("=== Mailing List ===\n");
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->emails[i]);
        }
    }
}