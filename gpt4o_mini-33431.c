//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define EMAIL_LENGTH 100

// Structure to represent a mailing list member
typedef struct {
    char email[EMAIL_LENGTH];
} Member;

// Structure to represent the mailing list
typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

// Function to initialize the mailing list
void initMailingList(MailingList *list) {
    list->count = 0;
}

// Function to add a member to the mailing list
int addMember(MailingList *list, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full! Cannot add more members.\n");
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            printf("Member with email \"%s\" already exists!\n", email);
            return -1;
        }
    }
    strcpy(list->members[list->count++].email, email);
    printf("Added member: %s\n", email);
    return 0;
}

// Function to remove a member from the mailing list
int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Removed member: %s\n", email);
            return 0;
        }
    }
    printf("No member with email \"%s\" found!\n", email);
    return -1;
}

// Function to list all members in the mailing list
void listMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Mailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->members[i].email);
    }
}

// Function to save the mailing list to a file
void saveMailingList(const MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to \"%s\".\n", filename);
}

// Function to load the mailing list from a file
void loadMailingList(MailingList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file for reading");
        return;
    }
    char buffer[EMAIL_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline
        addMember(list, buffer);
    }
    fclose(file);
    printf("Mailing list loaded from \"%s\".\n", filename);
}

// Main program
int main() {
    MailingList list;
    initMailingList(&list);
    int choice;
    char email[EMAIL_LENGTH];

    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add member\n");
        printf("2. Remove member\n");
        printf("3. List members\n");
        printf("4. Save mailing list\n");
        printf("5. Load mailing list\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline from the input buffer

        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                addMember(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline
                removeMember(&list, email);
                break;
            case 3:
                listMembers(&list);
                break;
            case 4:
                saveMailingList(&list, "mailing_list.txt");
                break;
            case 5:
                loadMailingList(&list, "mailing_list.txt");
                break;
            case 0:
                printf("Exiting the mailing list manager.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}