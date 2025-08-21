//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 100

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initialize_list(MailingList *list) {
    list->count = 0;
}

int add_email(MailingList *list, const char *email) {
    if (list->count >= MAX_EMAILS) {
        printf("Mailing list is full!\n");
        return -1;
    }
    strncpy(list->emails[list->count], email, EMAIL_LENGTH);
    list->emails[list->count][EMAIL_LENGTH - 1] = '\0'; // Ensure null-termination
    list->count++;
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
            return 0;
        }
    }
    printf("Email not found: %s\n", email);
    return -1;
}

void display_list(const MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty!\n");
        return;
    }
    printf("Current Mailing List (%d emails):\n", list->count);
    for (int i = 0; i < list->count; i++) {
        printf(" - %s\n", list->emails[i]);
    }
}

void save_list(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file for writing");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void load_list(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file for reading");
        return;
    }
    char buffer[EMAIL_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_EMAILS) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        add_email(list, buffer);
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

int main() {
    MailingList list;
    initialize_list(&list);
    
    int choice;
    char email[EMAIL_LENGTH];
    const char *filename = "mailing_list.txt";
    
    do {
        printf("\nMailing List Manager:\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display Mailing List\n");
        printf("4. Save Mailing List\n");
        printf("5. Load Mailing List\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Consume new line character left in buffer

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                add_email(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                remove_email(&list, email);
                break;
            case 3:
                display_list(&list);
                break;
            case 4:
                save_list(&list, filename);
                break;
            case 5:
                load_list(&list, filename);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
}