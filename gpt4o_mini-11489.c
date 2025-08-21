//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 100

typedef struct {
    char email[MAX_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_EMAILS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

void addSubscriber(MailingList *list, const char *email) {
    if (list->count < MAX_EMAILS) {
        strncpy(list->subscribers[list->count].email, email, MAX_LENGTH);
        list->count++;
        printf("Surprise! You have successfully added: %s\n", email);
    } else {
        printf("Oh no! You can't add more subscribers. The list is full.\n");
    }
}

void removeSubscriber(MailingList *list, const char *email) {
    int found = 0;
    for (int i = 0; i < list->count; ++i) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            found = 1;
            for (int j = i; j < list->count - 1; ++j) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Surprise! You have successfully removed: %s\n", email);
            break;
        }
    }
    if (!found) {
        printf("Oops! The email %s was not found in the list.\n", email);
    }
}

void displaySubscribers(MailingList *list) {
    printf("Current Subscribers (%d):\n", list->count);
    for (int i = 0; i < list->count; ++i) {
        printf(" - %s\n", list->subscribers[i].email);
    }
    if (list->count == 0) {
        printf("No subscribers yet! How surprising!\n");
    }
}

void clearList(MailingList *list) {
    list->count = 0;
    printf("Whoa! All subscribers have been cleared!\n");
}

int main() {
    MailingList mailingList;
    initializeList(&mailingList);

    char command[MAX_LENGTH];
    char email[MAX_LENGTH];

    printf("Welcome to the Surprise Mailing List Manager!\n");
    printf("Available commands: add <email>, remove <email>, display, clear, exit\n");

    while (1) {
        printf("Enter a command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("Error reading command. Exiting...\n");
            break;
        }

        // Remove newline character if present
        command[strcspn(command, "\n")] = '\0';

        if (strncmp(command, "add ", 4) == 0) {
            sscanf(command + 4, "%s", email);
            addSubscriber(&mailingList, email);
        } else if (strncmp(command, "remove ", 7) == 0) {
            sscanf(command + 7, "%s", email);
            removeSubscriber(&mailingList, email);
        } else if (strcmp(command, "display") == 0) {
            displaySubscribers(&mailingList);
        } else if (strcmp(command, "clear") == 0) {
            clearList(&mailingList);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Surprise Mailing List Manager. Take care!\n");
            break;
        } else {
            printf("Unexpected command! What a surprise! Try again.\n");
        }
    }

    return 0;
}