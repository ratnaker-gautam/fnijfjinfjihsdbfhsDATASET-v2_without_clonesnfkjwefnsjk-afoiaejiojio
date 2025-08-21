//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LEN 256

typedef struct {
    char email[MAX_LEN];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

void addEmail(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strcpy(list->emails[list->count].email, email);
        list->count++;
        printf("Successfully added: %s\n", email);
    } else {
        printf("Mailing list is full. Cannot add more emails.\n");
    }
}

void removeEmail(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i].email, email) == 0) {
            for (int j = i; j < list->count - 1; j++) {
                list->emails[j] = list->emails[j + 1];
            }
            list->count--;
            printf("Successfully removed: %s\n", email);
            return;
        }
    }
    printf("Email not found: %s\n", email);
}

void displayList(const MailingList *list) {
    if (list->count == 0) {
        printf("The mailing list is currently empty.\n");
        return;
    }
    printf("Current Mailing List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->emails[i].email);
    }
}

void menu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Display Mailing List\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    MailingList mailingList;
    initializeList(&mailingList);
    
    int choice;
    char email[MAX_LEN];

    while (1) {
        menu();
        scanf("%d", &choice);
        switch (choice) {
          case 1:
              printf("Enter email to add: ");
              scanf("%s", email);
              addEmail(&mailingList, email);
              break;
          case 2:
              printf("Enter email to remove: ");
              scanf("%s", email);
              removeEmail(&mailingList, email);
              break;
          case 3:
              displayList(&mailingList);
              break;
          case 4:
              printf("Exiting Mailing List Manager. Goodbye!\n");
              exit(0);
          default:
              printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}