//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LEN 256

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LEN];
    int count;
} MailingList;

void initialize_list(MailingList *list) {
    list->count = 0;
}

int is_email_valid(const char *email) {
    const char *at_pointer = strchr(email, '@');
    const char *dot_pointer = strrchr(email, '.');

    return at_pointer != NULL && dot_pointer != NULL && at_pointer < dot_pointer;
}

void add_email(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS && is_email_valid(email)) {
        strcpy(list->emails[list->count], email);
        list->count++;
        printf("Email '%s' added to the mailing list.\n", email);
    } else {
        printf("Failed to add email '%s': list is full or invalid email format.\n", email);
    }
}

void remove_email(MailingList *list, const char *email) {
    int found_index = -1;

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index != -1) {
        for (int i = found_index; i < list->count - 1; i++) {
            strcpy(list->emails[i], list->emails[i + 1]);
        }
        list->count--;
        printf("Email '%s' removed from the mailing list.\n", email);
    } else {
        printf("Email '%s' not found in the mailing list.\n", email);
    }
}

void display_list(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    
    printf("Current Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void save_list_to_file(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file '%s' for writing.\n", filename);
        return;
    }
    
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    
    fclose(file);
    printf("Mailing list saved to '%s'.\n", filename);
}

void load_list_from_file(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file '%s' for reading.\n", filename);
        return;
    }
    
    char buffer[EMAIL_LEN];
    initialize_list(list);
    while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_EMAILS) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
        if (is_email_valid(buffer)) {
            add_email(list, buffer);
        } else {
            printf("Invalid email format in file: %s\n", buffer);
        }
    }
    
    fclose(file);
    printf("Mailing list loaded from '%s'.\n", filename);
}

int main() {
    MailingList my_list;
    initialize_list(&my_list);
    
    int choice;
    char email[EMAIL_LEN];
    const char *filename = "mailing_list.txt";

    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display List\n");
        printf("4. Save List to File\n");
        printf("5. Load List from File\n");
        printf("6. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline left by scanf

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline character
                add_email(&my_list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline character
                remove_email(&my_list, email);
                break;
            case 3:
                display_list(&my_list);
                break;
            case 4:
                save_list_to_file(&my_list, filename);
                break;
            case 5:
                load_list_from_file(&my_list, filename);
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}