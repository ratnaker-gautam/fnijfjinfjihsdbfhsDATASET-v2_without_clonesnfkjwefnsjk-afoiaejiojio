//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 255

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initialize(MailingList *list) {
    list->count = 0;
    for (int i = 0; i < MAX_EMAILS; i++) {
        list->emails[i][0] = '\0';  // Initialize email strings
    }
}

void add_email(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, EMAIL_LENGTH - 1);
        list->emails[list->count][EMAIL_LENGTH - 1] = '\0'; // Ensure null-termination
        list->count++;
        printf("Email \"%s\" added successfully.\n", email);
    } else {
        printf("Error: Mailing list is full. Cannot add more emails.\n");
    }
}

void remove_email(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            found = 1;
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]); // Shift up the list
            }
            list->emails[list->count - 1][0] = '\0'; // Clear last email
            list->count--;
            printf("Email \"%s\" removed successfully.\n", email);
            break;
        }
    }
    if (!found) {
        printf("Error: Email \"%s\" not found in the list.\n", email);
    }
}

void display_emails(const MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
    } else {
        printf("Mailing List Emails (%d total):\n", list->count);
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->emails[i]);
        }
    }
}

void print_menu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList list;
    initialize(&list);
    int choice;
    char email[EMAIL_LENGTH];

    while (1) {
        print_menu();
        scanf("%d", &choice);
        getchar(); // Clear the newline character

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                add_email(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                remove_email(&list, email);
                break;
            case 3:
                display_emails(&list);
                break;
            case 4:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}