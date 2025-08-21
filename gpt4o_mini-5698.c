//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char emails[MAX_EMAILS][MAX_EMAIL_LENGTH];
    int count;
} MailingList;

void initialize(MailingList *list) {
    list->count = 0;
}

int add_email(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("Mailing list is full. Cannot add more emails.\n");
        return -1;
    }
    strncpy(list->emails[list->count], email, MAX_EMAIL_LENGTH);
    list->emails[list->count][MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
    list->count++;
    printf("Added email: %s\n", email);
    return 0;
}

int remove_email(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift remaining emails left
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Removed email: %s\n", email);
            return 0;
        }
    }
    printf("Email not found: %s\n", email);
    return -1;
}

void show_emails(const MailingList *list) {
    if (list->count == 0) {
        printf("No emails in the mailing list.\n");
    } else {
        printf("Current Mailing List:\n");
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->emails[i]);
        }
    }
}

void save_to_file(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < list->count; i++) {
            fprintf(file, "%s\n", list->emails[i]);
        }
        fclose(file);
        printf("Mailing list saved to %s.\n", filename);
    } else {
        printf("Could not open file for writing: %s\n", filename);
    }
}

void load_from_file(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char buffer[MAX_EMAIL_LENGTH];
        while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_EMAILS) {
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
            add_email(list, buffer);
        }
        fclose(file);
        printf("Mailing list loaded from %s.\n", filename);
    } else {
        printf("Could not open file for reading: %s\n", filename);
    }
}

int main() {
    MailingList list;
    initialize(&list);
    int choice;
    char email[MAX_EMAIL_LENGTH];
    
    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Show Emails\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                scanf("%s", email);
                add_email(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                scanf("%s", email);
                remove_email(&list, email);
                break;
            case 3:
                show_emails(&list);
                break;
            case 4:
                save_to_file(&list, "mailing_list.txt");
                break;
            case 5:
                load_from_file(&list, "mailing_list.txt");
                break;
            case 6:
                printf("Exiting the Mailing List Manager. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}