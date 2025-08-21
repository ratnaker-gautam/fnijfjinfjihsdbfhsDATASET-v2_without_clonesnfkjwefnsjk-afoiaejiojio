//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 255

typedef struct {
    char emails[MAX_EMAILS][MAX_EMAIL_LENGTH];
    int count;
} MailingList;

// Function to initialize the mailing list
void initMailingList(MailingList *list) {
    list->count = 0;
}

// Function to add an email to the list
void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, MAX_EMAIL_LENGTH);
        list->emails[list->count][MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null-termination
        list->count++;
        printf("Email %s added to the mailing list.\n", email);
    } else {
        printf("Mailing list is full! Cannot add more emails.\n");
    }
}

// Function to remove an email from the list
void removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift remaining emails down
            for (int j = i; j < list->count - 1; j++) {
                strncpy(list->emails[j], list->emails[j + 1], MAX_EMAIL_LENGTH);
            }
            list->count--;
            printf("Email %s removed from the mailing list.\n", email);
            return;
        }
    }
    printf("Email %s not found in the mailing list.\n", email);
}

// Function to display all emails in the list
void displayMailingList(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

// Function to save the mailing list to a file
void saveMailingList(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s.\n", filename);
}

// Function to load the mailing list from a file
void loadMailingList(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file for reading");
        return;
    }
    char line[MAX_EMAIL_LENGTH];
    while (fgets(line, sizeof(line), file) && list->count < MAX_EMAILS) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        addEmail(list, line);
    }
    fclose(file);
    printf("Mailing list loaded from %s.\n", filename);
}

// Main menu to interact with the mailing list
void displayMenu() {
    printf("\n=== Mailing List Manager ===\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Mailing List\n");
    printf("4. Save Mailing List\n");
    printf("5. Load Mailing List\n");
    printf("6. Exit\n");
    printf("============================\n");
    printf("Enter your choice: ");
}

int main() {
    MailingList list;
    initMailingList(&list);
    
    int choice;
    char email[MAX_EMAIL_LENGTH];
    char filename[50];

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Clear newline character
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addEmail(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeEmail(&list, email);
                break;
            case 3:
                displayMailingList(&list);
                break;
            case 4:
                printf("Enter filename to save: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                saveMailingList(&list, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                loadMailingList(&list, filename);
                break;
            case 6:
                printf("Exiting the Mailing List Manager. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}