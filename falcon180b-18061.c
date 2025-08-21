//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

// Subscriber data structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Mailing list data structure
typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers;
} MailingList;

// Function to initialize a mailing list
void initMailingList(MailingList* list) {
    list->numSubscribers = 0;
}

// Function to add a subscriber to the mailing list
void addSubscriber(MailingList* list, const char* name, const char* email) {
    if (list->numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Mailing list is full.\n");
        return;
    }

    strncpy(list->subscribers[list->numSubscribers].name, name, MAX_NAME_LENGTH);
    strncpy(list->subscribers[list->numSubscribers].email, email, MAX_EMAIL_LENGTH);

    list->numSubscribers++;
}

// Function to remove a subscriber from the mailing list
void removeSubscriber(MailingList* list, const char* email) {
    int i;

    for (i = 0; i < list->numSubscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            memset(&list->subscribers[i], 0, sizeof(Subscriber));
            list->numSubscribers--;
            return;
        }
    }

    printf("Error: Subscriber not found.\n");
}

// Function to send an email to all subscribers
void sendEmail(MailingList* list, const char* subject, const char* message) {
    int i;

    printf("Sending email to %d subscribers:\n", list->numSubscribers);

    for (i = 0; i < list->numSubscribers; i++) {
        printf("  %s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

// Main function
int main() {
    MailingList list;
    initMailingList(&list);

    addSubscriber(&list, "John Doe", "john@example.com");
    addSubscriber(&list, "Jane Doe", "jane@example.com");

    sendEmail(&list, "Test Email", "This is a test email.");

    removeSubscriber(&list, "john@example.com");

    sendEmail(&list, "Another Test Email", "This is another test email.");

    return 0;
}