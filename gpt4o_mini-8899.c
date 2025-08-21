//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 100
#define FILENAME "mailing_list.txt"

// Struct to represent a mailing list
typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

// Function to initialize the mailing list
void init_mailing_list(MailingList *list) {
    list->count = 0;
}

// Function to add an email to the mailing list
int add_email(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("Error: Mailing list is full.\n");
        return -1; // Error: list is full
    }
    strncpy(list->emails[list->count], email, MAX_LENGTH);
    list->count++;
    return 0; // Success
}

// Function to display the email addresses in the mailing list
void display_mailing_list(const MailingList *list) {
    printf("Mailing List (%d emails):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->emails[i]);
    }
}

// Function to load the mailing list from a file
void load_mailing_list(MailingList *list) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s for reading.\n", FILENAME);
        return;
    }
    while (fgets(list->emails[list->count], MAX_LENGTH, file) != NULL) {
        list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0; // Remove newline
        list->count++;
        if (list->count >= MAX_EMAILS) break;
    }
    fclose(file);
}

// Function to save the mailing list to a file
void save_mailing_list(const MailingList *list) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error: Could not open file %s for writing.\n", FILENAME);
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
}

// Function to search for an email in the mailing list
int search_email(const MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            return i; // Found
        }
    }
    return -1; // Not found
}

// Function to remove an email from the mailing list
int remove_email(MailingList *list, const char *email) {
    int index = search_email(list, email);
    if (index == -1) {
        printf("Error: Email %s not found in mailing list.\n", email);
        return -1; // Not found
    }
    for (int i = index; i < list->count - 1; i++) {
        strncpy(list->emails[i], list->emails[i + 1], MAX_LENGTH);
    }
    list->count--;
    return 0; // Success
}

// Main function to demonstrate the mailing list manager
int main() {
    MailingList list;
    init_mailing_list(&list);
    load_mailing_list(&list);

    int choice;
    char email[MAX_LENGTH];

    do {
        printf("\nMailing List Manager:\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Email List\n");
        printf("4. Save Mailing List\n");
        printf("5. Load Mailing List\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from input buffer

        switch (choice) {
            case 1: // Add Email
                printf("Enter email to add: ");
                fgets(email, MAX_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                add_email(&list, email);
                break;
            case 2: // Remove Email
                printf("Enter email to remove: ");
                fgets(email, MAX_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                remove_email(&list, email);
                break;
            case 3: // Display Email List
                display_mailing_list(&list);
                break;
            case 4: // Save Mailing List
                save_mailing_list(&list);
                printf("Mailing list saved.\n");
                break;
            case 5: // Load Mailing List
                load_mailing_list(&list);
                printf("Mailing list loaded.\n");
                break;
            case 6: // Exit
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}