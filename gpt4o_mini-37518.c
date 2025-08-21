//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][MAX_EMAIL_LENGTH];
    int count;
} MailingList;

// Function prototypes
void initializeList(MailingList* list);
void addEmail(MailingList* list, const char* email);
void removeEmail(MailingList* list, const char* email);
void displayList(const MailingList* list);
void saveToFile(const MailingList* list, const char* filename);
void loadFromFile(MailingList* list, const char* filename);
int emailExists(const MailingList* list, const char* email);

int main() {
    MailingList list;
    initializeList(&list);

    int choice;
    char email[MAX_EMAIL_LENGTH];
    const char* filename = "mailing_list.txt";

    loadFromFile(&list, filename);

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Emails\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addEmail(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeEmail(&list, email);
                break;
            case 3:
                displayList(&list);
                break;
            case 4:
                saveToFile(&list, filename);
                break;
            case 5:
                loadFromFile(&list, filename);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void initializeList(MailingList* list) {
    list->count = 0;
}

void addEmail(MailingList* list, const char* email) {
    if (list->count >= MAX_EMAILS) {
        printf("Mailing list is full. Cannot add more emails.\n");
        return;
    }
    if (emailExists(list, email)) {
        printf("Email already exists in the list.\n");
        return;
    }
    strncpy(list->emails[list->count++], email, MAX_EMAIL_LENGTH);
    printf("Email added: %s\n", email);
}

void removeEmail(MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strncpy(list->emails[j], list->emails[j + 1], MAX_EMAIL_LENGTH);
            }
            list->count--;
            printf("Email removed: %s\n", email);
            return;
        }
    }
    printf("Email not found in the list.\n");
}

void displayList(const MailingList* list) {
    if (list->count == 0) {
        printf("No emails in the mailing list.\n");
        return;
    }
    printf("Current Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void saveToFile(const MailingList* list, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s.\n", filename);
}

void loadFromFile(MailingList* list, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file for reading. File may not exist yet.\n");
        return;
    }
    initializeList(list);
    while (fgets(list->emails[list->count], MAX_EMAIL_LENGTH, file) && list->count < MAX_EMAILS) {
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0; // Remove newline
        list->count++;
    }
    fclose(file);
    printf("Mailing list loaded from %s.\n", filename);
}

int emailExists(const MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            return 1; // Email exists
        }
    }
    return 0; // Email does not exist
}