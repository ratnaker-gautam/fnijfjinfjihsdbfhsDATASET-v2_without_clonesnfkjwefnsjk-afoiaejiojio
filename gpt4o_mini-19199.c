//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define MAX_EMAIL_SIZE 255

typedef struct {
    char emails[MAX_LIST_SIZE][MAX_EMAIL_SIZE];
    int count;
} MailingList;

void initList(MailingList *list) {
    list->count = 0;
}

int addEmail(MailingList *list, const char *email) {
    if (list->count >= MAX_LIST_SIZE) {
        printf("Mailing list is full!\n");
        return -1;
    }
    strcpy(list->emails[list->count], email);
    list->count++;
    printf("Added: %s\n", email);
    return 0;
}

int removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Removed: %s\n", email);
            return 0;
        }
    }
    printf("%s not found in mailing list.\n", email);
    return -1;
}

void displayList(const MailingList *list) {
    if (list->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }
    
    printf("Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i]);
    }
}

int searchEmail(const MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            printf("%s is found at position %d.\n", email, i + 1);
            return 0;
        }
    }
    printf("%s not found in mailing list.\n", email);
    return -1;
}

int main() {
    MailingList myMailingList;
    initList(&myMailingList);

    int choice;
    char email[MAX_EMAIL_SIZE];

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add Email\n");
        printf("2. Remove Email\n");
        printf("3. Display List\n");
        printf("4. Search Email\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter email to add: ");
                scanf("%s", email);
                addEmail(&myMailingList, email);
                break;
            case 2:
                printf("Enter email to remove: ");
                scanf("%s", email);
                removeEmail(&myMailingList, email);
                break;
            case 3:
                displayList(&myMailingList);
                break;
            case 4:
                printf("Enter email to search: ");
                scanf("%s", email);
                searchEmail(&myMailingList, email);
                break;
            case 5:
                printf("Exiting the Mailing List Manager.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}