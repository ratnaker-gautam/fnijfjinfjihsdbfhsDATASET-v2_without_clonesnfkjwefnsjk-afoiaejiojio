//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 100

typedef struct MailingList {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

void initializeList(MailingList* list) {
    list->count = 0;
}

void addEmail(MailingList* list, const char* email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, MAX_LENGTH - 1);
        list->emails[list->count][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        list->count++;
        printf("Email %s added successfully.\n", email);
    } else {
        printf("Mailing list is full. Cannot add more emails.\n");
    }
}

void removeEmail(MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email %s removed successfully.\n", email);
            return;
        }
    }
    printf("Email %s not found in the mailing list.\n", email);
}

void displayEmails(const MailingList* list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Current mailing list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void saveToFile(const MailingList* list) {
    FILE* file = fopen("mailing_list.txt", "w");
    if (file == NULL) {
        perror("Could not open file to save mailing list");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved successfully to mailing_list.txt.\n");
}

void loadFromFile(MailingList* list) {
    FILE* file = fopen("mailing_list.txt", "r");
    if (file == NULL) {
        perror("Could not open file to load mailing list");
        return;
    }
    initializeList(list);
    while (fgets(list->emails[list->count], MAX_LENGTH, file) && list->count < MAX_EMAILS) {
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = '\0'; // remove newline
        list->count++;
    }
    fclose(file);
    printf("Mailing list loaded successfully with %d emails.\n", list->count);
}

int showMenu() {
    int choice;
    printf("\nMailing List Manager\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

int main() {
    MailingList list;
    initializeList(&list);
    int choice;

    while (1) {
        choice = showMenu();

        switch (choice) {
            case 1: {
                char email[MAX_LENGTH];
                printf("Enter email to add: ");
                scanf("%s", email);
                addEmail(&list, email);
                break;
            }
            case 2: {
                char email[MAX_LENGTH];
                printf("Enter email to remove: ");
                scanf("%s", email);
                removeEmail(&list, email);
                break;
            }
            case 3:
                displayEmails(&list);
                break;
            case 4:
                saveToFile(&list);
                break;
            case 5:
                loadFromFile(&list);
                break;
            case 6:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}