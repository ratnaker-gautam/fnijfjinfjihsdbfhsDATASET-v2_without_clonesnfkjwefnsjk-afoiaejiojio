//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 256

typedef struct {
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initializeMailingList(MailingList *list) {
    list->count = 0;
}

int subscribe(MailingList *list, const char *email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full. Cannot subscribe: %s\n", email);
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Email already subscribed: %s\n", email);
            return 0; // Already subscribed
        }
    }
    
    strcpy(list->subscribers[list->count].email, email);
    list->count++;
    printf("Subscribed successfully: %s\n", email);
    return 1; // Subscription successful
}

int unsubscribe(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            // Remove subscriber by shifting others
            for (int j = i; j < list->count - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->count--;
            printf("Unsubscribed successfully: %s\n", email);
            return 1; // Unsubscription successful
        }
    }
    printf("Email not found: %s\n", email);
    return 0; // Email not found
}

void viewSubscribers(const MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list.\n");
        return;
    }
    
    printf("Current Subscribers:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s\n", i + 1, list->subscribers[i].email);
    }
}

void sendMessage(const MailingList *list, const char *message) {
    if (list->count == 0) {
        printf("No subscribers to send messages to.\n");
        return;
    }
    
    printf("Sending message to all subscribers:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Sending to %s: %s\n", list->subscribers[i].email, message);
        // Simulate sending message
    }
    printf("Message sent to all %d subscribers.\n", list->count);
}

int main() {
    MailingList list;
    initializeMailingList(&list);

    int choice;
    char email[MAX_EMAIL_LENGTH];
    char message[512];

    while (1) {
        printf("\n--- Mailing List Manager ---\n");
        printf("1. Subscribe\n");
        printf("2. Unsubscribe\n");
        printf("3. View Subscribers\n");
        printf("4. Send Message\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter email to subscribe: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline
                subscribe(&list, email);
                break;
            case 2:
                printf("Enter email to unsubscribe: ");
                fgets(email, MAX_EMAIL_LENGTH, stdin);
                email[strcspn(email, "\n")] = '\0'; // Remove newline
                unsubscribe(&list, email);
                break;
            case 3:
                viewSubscribers(&list);
                break;
            case 4:
                printf("Enter message to send: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0'; // Remove newline
                sendMessage(&list, message);
                break;
            case 5:
                printf("Exiting mailing list manager. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}