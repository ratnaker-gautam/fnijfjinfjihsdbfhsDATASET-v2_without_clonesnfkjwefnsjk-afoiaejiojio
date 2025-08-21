//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} EmailListManager;

void initialize(EmailListManager *manager) {
    manager->count = 0;
}

int addEmail(EmailListManager *manager, const char *email) {
    if (manager->count >= MAX_EMAILS) {
        printf("Error: Email list is full!\n");
        return -1;
    }
    strcpy(manager->emails[manager->count], email);
    manager->count++;
    return 0;
}

void displayEmails(const EmailListManager *manager) {
    printf("Current Email List:\n");
    for (int i = 0; i < manager->count; i++) {
        printf("%d: %s\n", i + 1, manager->emails[i]);
    }
}

int removeEmail(EmailListManager *manager, const char *email) {
    for (int i = 0; i < manager->count; i++) {
        if (strcmp(manager->emails[i], email) == 0) {
            // Shift emails down
            for (int j = i; j < manager->count - 1; j++) {
                strcpy(manager->emails[j], manager->emails[j + 1]);
            }
            manager->count--;
            printf("Email '%s' removed successfully!\n", email);
            return 0;
        }
    }
    printf("Error: Email '%s' not found in the list!\n", email);
    return -1;
}

void saveToFile(const EmailListManager *manager, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not open file '%s' for writing!\n", filename);
        return;
    }
    for (int i = 0; i < manager->count; i++) {
        fprintf(file, "%s\n", manager->emails[i]);
    }
    fclose(file);
    printf("Email list saved to '%s'.\n", filename);
}

void loadFromFile(EmailListManager *manager, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s' for reading!\n", filename);
        return;
    }
    char buffer[EMAIL_LENGTH];
    while (fgets(buffer, EMAIL_LENGTH, file) && manager->count < MAX_EMAILS) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        addEmail(manager, buffer);
    }
    fclose(file);
    printf("Email list loaded from '%s'.\n", filename);
}

void printMenu() {
    printf("----- Email List Manager -----\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Save Emails to File\n");
    printf("5. Load Emails from File\n");
    printf("6. Exit\n");
}

int main() {
    EmailListManager manager;
    initialize(&manager);

    int choice;
    char email[EMAIL_LENGTH];
    char filename[256];

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume newline character left by scanf

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addEmail(&manager, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeEmail(&manager, email);
                break;
            case 3:
                displayEmails(&manager);
                break;
            case 4:
                printf("Enter filename to save: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                saveToFile(&manager, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                loadFromFile(&manager, filename);
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}