//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 1000
#define LINE_LENGTH 256

// Subscriber structure
typedef struct {
    char name[50];
    char email[100];
    bool status;
} Subscriber;

// Mailing list structure
typedef struct {
    Subscriber subs[MAX_SUBSCRIBERS];
    int count;
} MailingList;

// Function prototypes
void addSubscriber(MailingList *list, const char *name, const char *email);
void removeSubscriber(MailingList *list, const char *email);
void sendEmail(const MailingList *list, const char *subject, const char *message);
void printSubscribers(const MailingList *list);

int main() {
    MailingList list = {0};

    // Add some subscribers
    addSubscriber(&list, "John Doe", "john.doe@example.com");
    addSubscriber(&list, "Jane Smith", "jane.smith@example.com");

    // Send an email to all subscribers
    const char *subject = "Welcome to our mailing list!";
    const char *message = "Dear subscribers,\n\nWelcome to our new mailing list!\n\nBest regards,\nYour Mailing List Team.";
    sendEmail(&list, subject, message);

    // Print the list of subscribers
    printf("Subscribers:\n");
    printSubscribers(&list);

    // Remove a subscriber
    removeSubscriber(&list, "jane.smith@example.com");

    // Print the updated list of subscribers
    printf("\nUpdated subscribers:\n");
    printSubscribers(&list);

    return 0;
}

void addSubscriber(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(list->subs[list->count].name, name);
    strcpy(list->subs[list->count].email, email);
    list->subs[list->count].status = true;
    list->count++;
}

void removeSubscriber(MailingList *list, const char *email) {
    int i;

    for (i = 0; i < list->count; i++) {
        if (strcmp(list->subs[i].email, email) == 0) {
            memmove(&list->subs[i], &list->subs[i + 1], sizeof(Subscriber) * (list->count - i - 1));
            list->count--;
            break;
        }
    }
}

void sendEmail(const MailingList *list, const char *subject, const char *message) {
    int i;

    for (i = 0; i < list->count; i++) {
        printf("Sending email to %s (%s)\n", list->subs[i].name, list->subs[i].email);
        // Send email code here
    }
}

void printSubscribers(const MailingList *list) {
    int i;

    for (i = 0; i < list->count; i++) {
        printf("%s (%s) - %s\n", list->subs[i].name, list->subs[i].email, list->subs[i].status ? "Active" : "Inactive");
    }
}