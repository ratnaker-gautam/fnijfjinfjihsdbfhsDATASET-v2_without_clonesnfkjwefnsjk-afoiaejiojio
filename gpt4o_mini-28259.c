//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 100
#define FILENAME "mailing_list.txt"

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, EMAIL_LENGTH);
        list->emails[list->count][EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
        list->count++;
        return 1;
    }
    return 0;
}

int removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            return 1;
        }
    }
    return 0;
}

void displayEmails(const MailingList *list) {
    printf("Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void saveToFile(const MailingList *list) {
    FILE *file = fopen(FILENAME, "w");
    if (file) {
        for (int i = 0; i < list->count; i++) {
            fprintf(file, "%s\n", list->emails[i]);
        }
        fclose(file);
    } else {
        printf("Error saving to file.\n");
    }
}

void loadFromFile(MailingList *list) {
    FILE *file = fopen(FILENAME, "r");
    if (file) {
        while (fgets(list->emails[list->count], EMAIL_LENGTH, file) && list->count < MAX_EMAILS) {
            list->emails[list->count][strcspn(list->emails[list->count], "\n")] = '\0'; // Remove newline
            list->count++;
        }
        fclose(file);
    } else {
        printf("Error loading from file.\n");
    }
}

int main() {
    MailingList list;
    initializeList(&list);
    loadFromFile(&list);

    int choice;
    char email[EMAIL_LENGTH];

    while (1) {
        printf("\nMailing List Manager:\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Emails\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline
                if (addEmail(&list, email)) {
                    printf("Email added successfully!\n");
                } else {
                    printf("Mailing list is full. Cannot add email.\n");
                }
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline
                if (removeEmail(&list, email)) {
                    printf("Email removed successfully!\n");
                } else {
                    printf("Email not found in the list.\n");
                }
                break;
            case 3:
                displayEmails(&list);
                break;
            case 4:
                saveToFile(&list);
                printf("Mailing list saved to file.\n");
                break;
            case 5:
                loadFromFile(&list);
                printf("Mailing list loaded from file.\n");
                break;
            case 6:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}