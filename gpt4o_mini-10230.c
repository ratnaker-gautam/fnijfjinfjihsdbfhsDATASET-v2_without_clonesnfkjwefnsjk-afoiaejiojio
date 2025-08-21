//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define EMAIL_LENGTH 255

typedef struct {
    char email[EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addSubscriber(MailingList *list, const char *email) {
    if (list->count < MAX_SUBSCRIBERS) {
        strcpy(list->subscribers[list->count].email, email);
        list->count++;
        printf("Added subscriber: %s\n", email);
        return 1;
    } else {
        printf("Cannot add subscriber. Mailing list is full.\n");
        return 0;
    }
}

int removeSubscriber(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Removing subscriber: %s\n", email);
            list->subscribers[i] = list->subscribers[list->count - 1];
            list->count--;
            return 1;
        }
    }
    printf("Subscriber %s not found.\n", email);
    return 0;
}

void listSubscribers(MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list.\n");
    } else {
        printf("Mailing List Subscribers:\n");
        for (int i = 0; i < list->count; i++) {
            printf("%d: %s\n", i + 1, list->subscribers[i].email);
        }
    }
}

void sendEmailToSubscribers(MailingList *list, const char *subject, const char *message) {
    if (list->count == 0) {
        printf("No subscribers to send emails to.\n");
        return;
    }
    printf("Sending email with subject: '%s' to the following subscribers:\n", subject);
    for (int i = 0; i < list->count; i++) {
        printf("Sending email to: %s\n", list->subscribers[i].email);
        // Simulate sending email
        printf("Email Sent: %s\n\n", message);
    }
}

int main() {
    MailingList mailingList;
    initializeList(&mailingList);

    int choice;
    char email[EMAIL_LENGTH];
    char subject[100];
    char message[500];

    do {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Add Subscriber\n");
        printf("2. Remove Subscriber\n");
        printf("3. List Subscribers\n");
        printf("4. Send Email to Subscribers\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from the input buffer

        switch (choice) {
            case 1:
                printf("Enter subscriber email: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                addSubscriber(&mailingList, email);
                break;
            case 2:
                printf("Enter subscriber email to remove: ");
                fgets(email, EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character
                removeSubscriber(&mailingList, email);
                break;
            case 3:
                listSubscribers(&mailingList);
                break;
            case 4:
                printf("Enter subject: ");
                fgets(subject, sizeof(subject), stdin);
                subject[strcspn(subject, "\n")] = 0; // Remove newline character
                printf("Enter message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = 0; // Remove newline character
                sendEmailToSubscribers(&mailingList, subject, message);
                break;
            case 0:
                printf("Exiting the Mailing List Manager. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}