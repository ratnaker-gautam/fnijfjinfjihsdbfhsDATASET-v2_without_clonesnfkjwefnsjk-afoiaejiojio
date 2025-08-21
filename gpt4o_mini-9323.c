//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 255
#define INPUT_BUFFER 512

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

// Function prototypes
void displayMenu();
void addMember(MailingList *list);
void removeMember(MailingList *list);
void displayMembers(const MailingList *list);
void saveMembers(const MailingList *list, const char *filename);
void loadMembers(MailingList *list, const char *filename);

int main() {
    MailingList mailingList = { .count = 0 };
    int choice;
    const char *filename = "mailing_list.txt";

    loadMembers(&mailingList, filename);

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        switch (choice) {
            case 1:
                addMember(&mailingList);
                break;
            case 2:
                removeMember(&mailingList);
                break;
            case 3:
                displayMembers(&mailingList);
                break;
            case 4:
                saveMembers(&mailingList, filename);
                break;
            case 5:
                printf("Exiting program.\n");
                saveMembers(&mailingList, filename);
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void displayMenu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Member\n");
    printf("2. Remove Member\n");
    printf("3. Display Members\n");
    printf("4. Save Members\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void addMember(MailingList *list) {
    if (list->count >= MAX_MEMBERS) {
        printf("Member limit reached! Cannot add more members.\n");
        return;
    }

    char email[MAX_EMAIL_LENGTH];
    printf("Enter email address: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline character

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            printf("Email already exists in the mailing list!\n");
            return;
        }
    }

    strcpy(list->members[list->count++].email, email);
    printf("Member added: %s\n", email);
}

void removeMember(MailingList *list) {
    char email[MAX_EMAIL_LENGTH];
    printf("Enter email address to remove: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline character

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            // Shift members down
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Member removed: %s\n", email);
            return;
        }
    }
    printf("Email not found in the mailing list!\n");
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }

    printf("Current Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s\n", i + 1, list->members[i].email);
    }
}

void saveMembers(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for saving");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->members[i].email);
    }
    fclose(file);
    printf("Members saved to %s\n", filename);
}

void loadMembers(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No previous mailing list found. Starting fresh.\n");
        return;
    }

    while (fgets(list->members[list->count].email, sizeof(list->members[list->count].email), file) != NULL) {
        list->members[list->count].email[strcspn(list->members[list->count].email, "\n")] = 0; // Remove newline character
        list->count++;
        if (list->count >= MAX_MEMBERS) {
            break;
        }
    }
    fclose(file);
    printf("Members loaded from %s\n", filename);
}