//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 50

// Structure to hold email addresses
typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

// Function prototypes
void initializeList(MailingList *list);
void addEmail(MailingList *list, const char *email);
void removeEmail(MailingList *list, const char *email);
void displayList(const MailingList *list);
void saveListToFile(const MailingList *list, const char *filename);
void loadListFromFile(MailingList *list, const char *filename);
void displayMenu();

int main() {
    MailingList list;
    initializeList(&list);
    loadListFromFile(&list, "mailinglist.txt");

    int choice;
    char email[MAX_LENGTH];

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch(choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // remove newline character
                addEmail(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // remove newline character
                removeEmail(&list, email);
                break;
            case 3:
                displayList(&list);
                break;
            case 4:
                saveListToFile(&list, "mailinglist.txt");
                printf("List saved to mailinglist.txt\n");
                break;
            case 5:
                loadListFromFile(&list, "mailinglist.txt");
                printf("List loaded from mailinglist.txt\n");
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

// Initialize the mailing list
void initializeList(MailingList *list) {
    list->count = 0;
}

// Add email to the list
void addEmail(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("List is full! Cannot add email.\n");
        return;
    }
    strcpy(list->emails[list->count], email);
    list->count++;
    printf("Email added: %s\n", email);
}

// Remove email from the list
void removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email removed: %s\n", email);
            return;
        }
    }
    printf("Email not found: %s\n", email);
}

// Display emails in the list
void displayList(const MailingList *list) {
    printf("Mailing List (%d emails):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

// Save the mailing list to a file
void saveListToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
}

// Load the mailing list from a file
void loadListFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    
    initializeList(list);
    while (fgets(list->emails[list->count], sizeof(list->emails[list->count]), file) != NULL) {
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0; // remove newline
        list->count++;
    }
    fclose(file);
}

// Display the menu
void displayMenu() {
    printf("\n--- Mailing List Manager ---\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Emails\n");
    printf("4. Save List to File\n");
    printf("5. Load List from File\n");
    printf("0. Exit\n");
}