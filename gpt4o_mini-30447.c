//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_LIST_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    char name[MAX_LIST_LENGTH];
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initList(MailingList* list, const char* name) {
    strncpy(list->name, name, MAX_LIST_LENGTH);
    list->count = 0;
}

int addSubscriber(MailingList* list, const char* email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("List is full!\n");
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Email already subscribed!\n");
            return -1;
        }
    }
    strncpy(list->subscribers[list->count].email, email, MAX_EMAIL_LENGTH);
    list->count++;
    printf("Added: %s to %s\n", email, list->name);
    return 0;
}

int removeSubscriber(MailingList* list, const char* email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            // Shift subscribers
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Removed: %s from %s\n", email, list->name);
            return 0;
        }
    }
    printf("Email not found!\n");
    return -1;
}

void displaySubscribers(const MailingList* list) {
    printf("Subscribers in %s:\n", list->name);
    for (int i = 0; i < list->count; i++) {
        printf(" - %s\n", list->subscribers[i].email);
    }
}

void sendNewsletter(const MailingList* list, const char* message) {
    printf("Sending newsletter to %s:\n", list->name);
    for (int i = 0; i < list->count; i++) {
        printf("To: %s\nMessage: %s\n\n", list->subscribers[i].email, message);
    }
}

int main() {
    MailingList myList;
    char email[MAX_EMAIL_LENGTH];
    char action[20];
    char message[256];

    initList(&myList, "Weekly Updates");

    while (1) {
        printf("Enter action (subscribe/unsubscribe/display/send/exit): ");
        scanf("%s", action);

        if (strcmp(action, "subscribe") == 0) {
            printf("Enter email: ");
            scanf("%s", email);
            addSubscriber(&myList, email);
        } else if (strcmp(action, "unsubscribe") == 0) {
            printf("Enter email: ");
            scanf("%s", email);
            removeSubscriber(&myList, email);
        } else if (strcmp(action, "display") == 0) {
            displaySubscribers(&myList);
        } else if (strcmp(action, "send") == 0) {
            printf("Enter message: ");
            getchar(); // Consume newline from previous input
            fgets(message, 256, stdin);
            message[strcspn(message, "\n")] = 0; // Remove trailing newline
            sendNewsletter(&myList, message);
        } else if (strcmp(action, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown action!\n");
        }
    }

    return 0;
}