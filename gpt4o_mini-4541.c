//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define EMAIL_LENGTH 256

typedef struct {
    char email_addresses[MAX_LIST_SIZE][EMAIL_LENGTH];
    int count;
} MailingList;

void init_list(MailingList *list) {
    list->count = 0;
}

int add_email(MailingList *list, const char *email) {
    if (list->count >= MAX_LIST_SIZE) {
        printf("Cannot add email: list is full.\n");
        return -1;
    }
    strncpy(list->email_addresses[list->count], email, EMAIL_LENGTH);
    list->email_addresses[list->count][EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
    list->count++;
    return 0;
}

int remove_email(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->email_addresses[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->email_addresses[j], list->email_addresses[j + 1]);
            }
            list->count--;
            return 0;
        }
    }
    printf("Email not found: %s\n", email);
    return -1;
}

void display_emails(const MailingList *list) {
    if (list->count == 0) {
        printf("No email addresses in the list.\n");
        return;
    }
    printf("Mailing List (%d emails):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->email_addresses[i]);
    }
}

int main() {
    MailingList my_list;
    char email[EMAIL_LENGTH];
    int choice;

    init_list(&my_list);

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Emails\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove the newline character
                add_email(&my_list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove the newline character
                remove_email(&my_list, email);
                break;
            case 3:
                display_emails(&my_list);
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}