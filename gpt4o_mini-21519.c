//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 100

typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

void displayBanner() {
    printf("==============================================\n");
    printf("        Cyberpunk Mailing List Manager       \n");
    printf("==============================================\n");
}

void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, MAX_LENGTH);
        list->emails[list->count][MAX_LENGTH - 1] = '\0';  // Ensure null-termination
        list->count++;
        printf("Email %s added to the list.\n", email);
    } else {
        printf("Error: Cannot add more emails. List is full.\n");
    }
}

void removeEmail(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            found = 1;
            // Shift emails to remove the target
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email %s removed from the list.\n", email);
            break;
        }
    }
    if (!found) {
        printf("Error: Email %s not found in the list.\n", email);
    }
}

void displayEmails(MailingList *list) {
    printf("\nCurrent Email List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void saveList(MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "w");
    if (file) {
        for (int i = 0; i < list->count; i++) {
            fprintf(file, "%s\n", list->emails[i]);
        }
        fclose(file);
        printf("Mailing list saved to mailing_list.txt.\n");
    } else {
        printf("Error: Could not open file for saving!\n");
    }
}

void loadList(MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "r");
    if (file) {
        while (fgets(list->emails[list->count], MAX_LENGTH, file) && list->count < MAX_EMAILS) {
            // Remove newline character
            list->emails[list->count][strcspn(list->emails[list->count], "\n")] = 0;  
            list->count++;
        }
        fclose(file);
        printf("Mailing list loaded from mailing_list.txt.\n");
    } else {
        printf("No previous mailing list found. Starting fresh.\n");
    }
}

int main() {
    MailingList list = {.count = 0};
    int choice;
    char email[MAX_LENGTH];

    displayBanner();
    loadList(&list);

    while (1) {
        printf("\nChoose an action:\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Emails\n");
        printf("4. Save Mailing List\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();  // consume newline

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, MAX_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                addEmail(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, MAX_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                removeEmail(&list, email);
                break;
            case 3:
                displayEmails(&list);
                break;
            case 4:
                saveList(&list);
                break;
            case 5:
                saveList(&list);
                printf("Exiting... Stay safe in the neon haze.\n");
                return 0;
            default:
                printf("Invalid choice, don't get lost in the matrix.\n");
                break;
        }
    }

    return 0;
}