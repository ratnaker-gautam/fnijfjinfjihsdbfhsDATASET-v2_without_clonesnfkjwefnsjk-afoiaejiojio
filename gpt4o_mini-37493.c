//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define EMAIL_LENGTH 50

typedef struct {
    char email[EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeMailingList(MailingList *list) {
    list->count = 0;
}

void addMember(MailingList *list, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full! Can't add more members.\n");
        return;
    }
    strcpy(list->members[list->count].email, email);
    list->count++;
    printf("Added %s to the mailing list.\n", email);
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    printf("Current members of the mailing list:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->members[i].email);
    }
}

void removeMember(MailingList *list, const char *email) {
    int found = -1;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Email %s not found in the mailing list.\n", email);
        return;
    }

    for (int i = found; i < list->count - 1; i++) {
        list->members[i] = list->members[i + 1];
    }
    list->count--;
    printf("Removed %s from the mailing list.\n", email);
}

void saveMailingList(const MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s\n", list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to mailing_list.txt.\n");
}

void loadMailingList(MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "r");
    if (!file) {
        printf("No existing mailing list found.\n");
        return;
    }

    while (fgets(list->members[list->count].email, EMAIL_LENGTH, file) != NULL) {
        strtok(list->members[list->count].email, "\n"); // Removes trailing newline
        list->count++;
        if (list->count >= MAX_MEMBERS) {
            printf("Reached maximum member limit while loading mailing list.\n");
            break;
        }
    }
    fclose(file);
    printf("Loaded mailing list with %d members.\n", list->count);
}

void displayMenu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Member\n");
    printf("2. Remove Member\n");
    printf("3. Display Members\n");
    printf("4. Save Mailing List\n");
    printf("5. Load Mailing List\n");
    printf("0. Exit\n");
}

int main() {
    MailingList list;
    initializeMailingList(&list);
    loadMailingList(&list);

    int choice;
    char email[EMAIL_LENGTH];

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline left by scanf

        switch (choice) {
            case 1:
                printf("Enter email address to add: ");
                fgets(email, EMAIL_LENGTH, stdin);
                strtok(email, "\n"); // Removes trailing newline
                addMember(&list, email);
                break;
            case 2:
                printf("Enter email address to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                strtok(email, "\n");
                removeMember(&list, email);
                break;
            case 3:
                displayMembers(&list);
                break;
            case 4:
                saveMailingList(&list);
                break;
            case 5:
                loadMailingList(&list);
                break;
            case 0:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}