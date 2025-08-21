//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addEmail(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        return -1; // List is full
    }
    strcpy(list->emails[list->count], email);
    list->count++;
    return 0; // Successful addition
}

int removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift emails down to fill the gap
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            return 0; // Successfully removed
        }
    }
    return -1; // Email not found
}

void displayEmails(const MailingList *list) {
    if (list->count == 0) {
        printf("No email addresses in the mailing list.\n");
        return;
    }
    printf("Current Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->emails[i]);
    }
}

int saveToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        return -1; // Unable to open file
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    return 0; // Successfully saved
}

int loadFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1; // Unable to open file
    }
    char buffer[MAX_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_EMAILS) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        addEmail(list, buffer);
    }
    fclose(file);
    return 0; // Successfully loaded
}

void printMenu() {
    printf("Mailing List Manager\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
}

int main() {
    MailingList list;
    initializeList(&list);
    int choice;
    char email[MAX_LENGTH];
    char filename[MAX_LENGTH];

    while (1) {
        printMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                if (addEmail(&list, email) == 0) {
                    printf("Email added successfully.\n");
                } else {
                    printf("Error: Mailing list is full.\n");
                }
                break;

            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                if (removeEmail(&list, email) == 0) {
                    printf("Email removed successfully.\n");
                } else {
                    printf("Error: Email not found.\n");
                }
                break;

            case 3:
                displayEmails(&list);
                break;

            case 4:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (saveToFile(&list, filename) == 0) {
                    printf("Saved successfully.\n");
                } else {
                    printf("Error: Could not save to file.\n");
                }
                break;

            case 5:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (loadFromFile(&list, filename) == 0) {
                    printf("Loaded successfully.\n");
                } else {
                    printf("Error: Could not load from file.\n");
                }
                break;

            case 6:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}