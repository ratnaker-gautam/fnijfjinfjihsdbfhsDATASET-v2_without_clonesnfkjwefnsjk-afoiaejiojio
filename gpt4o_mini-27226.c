//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LEN 255
#define MAX_LIST_SIZE 100

typedef struct {
    char emails[MAX_LIST_SIZE][MAX_EMAIL_LEN];
    int count;
} MailingList;

// Function declarations
void initMailingList(MailingList* list);
int addEmail(MailingList* list, const char* email);
int removeEmail(MailingList* list, const char* email);
void displayEmails(const MailingList* list);
int isValidEmail(const char* email);

int main() {
    MailingList list;
    initMailingList(&list);
    int choice;
    char email[MAX_EMAIL_LEN];

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Emails\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter Email to Add: ");
                fgets(email, MAX_EMAIL_LEN, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                
                if (addEmail(&list, email)) {
                    printf("Email added successfully.\n");
                } else {
                    printf("Failed to add email. List may be full or email may be invalid.\n");
                }
                break;

            case 2:
                printf("Enter Email to Remove: ");
                fgets(email, MAX_EMAIL_LEN, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character

                if (removeEmail(&list, email)) {
                    printf("Email removed successfully.\n");
                } else {
                    printf("Failed to remove email. Email may not exist.\n");
                }
                break;

            case 3:
                displayEmails(&list);
                break;

            case 4:
                printf("Exiting the program.\n");
                break;

            default:
                printf("Invalid choice. Please select again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initMailingList(MailingList* list) {
    list->count = 0;
}

int addEmail(MailingList* list, const char* email) {
    if (list->count >= MAX_LIST_SIZE || !isValidEmail(email)) {
        return 0; // Failed to add
    }
    strcpy(list->emails[list->count], email);
    list->count++;
    return 1; // Successfully added
}

int removeEmail(MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift emails to the left
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            return 1; // Successfully removed
        }
    }
    return 0; // Email not found
}

void displayEmails(const MailingList* list) {
    printf("\nCurrent Mailing List:\n");
    if (list->count == 0) {
        printf("The mailing list is empty.\n");
    } else {
        for (int i = 0; i < list->count; i++) {
            printf("%s\n", list->emails[i]);
        }
    }
}

int isValidEmail(const char* email) {
    // Basic validation: check for '@' and '.'
    return (strchr(email, '@') != NULL && strchr(email, '.') != NULL);
}