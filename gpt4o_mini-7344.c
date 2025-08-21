//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, EMAIL_LENGTH);
        list->count++;
        printf("Oh sweet love, you have added %s to our list of hearts!\n", email);
    } else {
        printf("Alas, our sweet list is full, unable to add more lovers.\n");
    }
}

void removeEmail(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            found = 1;
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Farewell, dear %s! You have been removed from our list of cherished souls.\n", email);
            break;
        }
    }
    if (!found) {
        printf("Oh no! We couldn’t find %s in our list of beloveds.\n", email);
    }
}

void displayEmails(const MailingList *list) {
    if (list->count == 0) {
        printf("Our hearts are empty, there are no emails to display.\n");
        return;
    }
    printf("Here lies the cherished list of love:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s\n", i + 1, list->emails[i]);
    }
}

int main() {
    MailingList myList;
    initializeList(&myList);

    char choice;
    char email[EMAIL_LENGTH];

    printf("Welcome to the Romance Mailing List Manager!\n");

    while (1) {
        printf("\nWould you like to add (A), remove (R), or display (D) emails? (X to exit) \n");
        choice = getchar();
        getchar(); // to consume the newline character
        
        if (choice == 'A' || choice == 'a') {
            printf("Please enter the email you wish to add: ");
            fgets(email, EMAIL_LENGTH, stdin);
            email[strcspn(email, "\n")] = '\0'; // Remove newline
            addEmail(&myList, email);
        } else if (choice == 'R' || choice == 'r') {
            printf("Please enter the email you wish to remove: ");
            fgets(email, EMAIL_LENGTH, stdin);
            email[strcspn(email, "\n")] = '\0'; // Remove newline
            removeEmail(&myList, email);
        } else if (choice == 'D' || choice == 'd') {
            displayEmails(&myList);
        } else if (choice == 'X' || choice == 'x') {
            printf("Goodbye, dear friend! May your heart always be filled with love!\n");
            break;
        } else {
            printf("Oh, misunderstanding! Please choose a valid option.\n");
        }
    }

    return 0;
}