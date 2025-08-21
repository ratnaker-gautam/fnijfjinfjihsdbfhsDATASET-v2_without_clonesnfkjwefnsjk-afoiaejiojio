//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char emails[MAX_MEMBERS][MAX_EMAIL_LENGTH];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addMember(MailingList *list, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        return -1; // List full
    }
    strncpy(list->emails[list->count], email, MAX_EMAIL_LENGTH);
    list->emails[list->count][MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
    list->count++;
    return 0; // Success
}

int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift members down
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            return 0; // Success
        }
    }
    return -1; // Email not found
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

void saveToFile(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->emails[i]);
    }
    fclose(file);
    printf("Mailing list saved to %s\n", filename);
}

void loadFromFile(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    char email[MAX_EMAIL_LENGTH];
    while (fgets(email, sizeof(email), file) && list->count < MAX_MEMBERS) {
        email[strcspn(email, "\n")] = '\0'; // Remove newline char
        addMember(list, email);
    }
    fclose(file);
    printf("Mailing list loaded from %s\n", filename);
}

void displayMenu() {
    printf("\n--- Mailing List Manager ---\n");
    printf("1. Add Member\n");
    printf("2. Remove Member\n");
    printf("3. Display Members\n");
    printf("4. Save to File\n");
    printf("5. Load from File\n");
    printf("6. Exit\n");
    printf("---------------------------\n");
}

int main() {
    MailingList list;
    initializeList(&list);
    
    int choice;
    char email[MAX_EMAIL_LENGTH];
    char filename[100];
    
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                scanf("%s", email);
                if (addMember(&list, email) == 0) {
                    printf("Email added successfully!\n");
                } else {
                    printf("Mailing list is full!\n");
                }
                break;
            case 2:
                printf("Enter email to remove: ");
                scanf("%s", email);
                if (removeMember(&list, email) == 0) {
                    printf("Email removed successfully!\n");
                } else {
                    printf("Email not found!\n");
                }
                break;
            case 3:
                displayMembers(&list);
                break;
            case 4:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                saveToFile(&list, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                loadFromFile(&list, filename);
                break;
            case 6:
                printf("Exiting... Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}