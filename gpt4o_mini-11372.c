//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LENGTH 256

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addMember(MailingList *list, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Error: Mailing list is full!\n");
        return -1;
    }
    if (strlen(email) >= MAX_EMAIL_LENGTH) {
        printf("Error: Email is too long!\n");
        return -1;
    }
    strcpy(list->members[list->count].email, email);
    list->count++;
    printf("Added: %s\n", email);
    return 0;
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }
    printf("Mailing list members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->members[i].email);
    }
}

int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            printf("Removed: %s\n", email);
            return 0;
        }
    }
    printf("Error: Email not found!\n");
    return -1;
}

void clearList(MailingList *list) {
    list->count = 0;
    printf("Mailing list cleared.\n");
}

void showMenu() {
    printf("\nMailing List Manager\n");
    printf("1. Add member\n");
    printf("2. Remove member\n");
    printf("3. Display members\n");
    printf("4. Clear list\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList list;
    initializeList(&list);
    int choice;
    char email[MAX_EMAIL_LENGTH];

    while (1) {
        showMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                scanf("%s", email);
                addMember(&list, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                scanf("%s", email);
                removeMember(&list, email);
                break;
            case 3:
                displayMembers(&list);
                break;
            case 4:
                clearList(&list);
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