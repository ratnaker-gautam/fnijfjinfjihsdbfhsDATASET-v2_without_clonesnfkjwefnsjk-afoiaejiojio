//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define EMAIL_LENGTH 256

typedef struct {
    char email[EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initialize_list(MailingList *list) {
    list->count = 0;
}

int add_subscriber(MailingList *list, const char *email) {
    if (list->count < MAX_SUBSCRIBERS) {
        strncpy(list->subscribers[list->count].email, email, EMAIL_LENGTH);
        list->subscribers[list->count].email[EMAIL_LENGTH - 1] = '\0'; // Ensure null-termination
        list->count++;
        return 1; // Success
    }
    return 0; // List is full
}

int remove_subscriber(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            // Shift the remaining subscribers down
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            return 1; // Success
        }
    }
    return 0; // Not found
}

void print_subscribers(const MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list.\n");
    } else {
        printf("Mailing List Subscribers (%d total):\n", list->count);
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->subscribers[i].email);
        }
    }
}

void save_list_to_file(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < list->count; i++) {
            fprintf(file, "%s\n", list->subscribers[i].email);
        }
        fclose(file);
        printf("Mailing list saved to %s\n", filename);
    } else {
        printf("Failed to open file for writing.\n");
    }
}

void load_list_from_file(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char buffer[EMAIL_LENGTH];
        while (fgets(buffer, sizeof(buffer), file) && list->count < MAX_SUBSCRIBERS) {
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
            add_subscriber(list, buffer);
        }
        fclose(file);
        printf("Mailing list loaded from %s, %d subscribers added.\n", filename, list->count);
    } else {
        printf("Failed to open file for reading.\n");
    }
}

int main() {
    MailingList mailingList;
    initialize_list(&mailingList);
    
    int choice;
    char email[EMAIL_LENGTH];
    
    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Subscriber\n");
        printf("2. Remove Subscriber\n");
        printf("3. Print Subscribers\n");
        printf("4. Save List to File\n");
        printf("5. Load List from File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        
        scanf("%d", &choice);
        getchar(); // Clear newline character left in buffer
        
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                if (add_subscriber(&mailingList, email)) {
                    printf("Subscriber added: %s\n", email);
                } else {
                    printf("Mailing list is full.\n");
                }
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                if (remove_subscriber(&mailingList, email)) {
                    printf("Subscriber removed: %s\n", email);
                } else {
                    printf("Email not found in the list.\n");
                }
                break;
            case 3:
                print_subscribers(&mailingList);
                break;
            case 4:
                save_list_to_file(&mailingList, "subscribers.txt");
                break;
            case 5:
                load_list_from_file(&mailingList, "subscribers.txt");
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}