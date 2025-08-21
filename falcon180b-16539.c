//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the structure for each subscriber
typedef struct {
    char name[50];
    char email[100];
    int subscribed;
} Subscriber;

// Initialize the list of subscribers
void initList(Subscriber list[]) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        strcpy(list[i].name, "");
        strcpy(list[i].email, "");
        list[i].subscribed = 0;
    }
}

// Add a new subscriber to the list
void addSubscriber(Subscriber list[], char* name, char* email) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (list[i].subscribed == 0) {
            strcpy(list[i].name, name);
            strcpy(list[i].email, email);
            list[i].subscribed = 1;
            printf("Subscriber added: %s (%s)\n", name, email);
            return;
        }
    }
    printf("Sorry, the list is full.\n");
}

// Remove a subscriber from the list
void removeSubscriber(Subscriber list[], char* email) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (strcmp(list[i].email, email) == 0) {
            list[i].subscribed = 0;
            printf("Subscriber removed: %s\n", email);
            return;
        }
    }
    printf("Subscriber not found.\n");
}

// Print the list of subscribers
void printList(Subscriber list[]) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (list[i].subscribed == 1) {
            printf("%s (%s)\n", list[i].name, list[i].email);
        }
    }
}

// Send an email to all subscribed users
void sendEmail(Subscriber list[], char* subject, char* message) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (list[i].subscribed == 1) {
            printf("Sending email to %s (%s)\n", list[i].name, list[i].email);
        }
    }
}

int main() {
    Subscriber list[MAX_SUBSCRIBERS];
    initList(list);

    addSubscriber(list, "John Doe", "john.doe@example.com");
    addSubscriber(list, "Jane Doe", "jane.doe@example.com");

    printList(list);

    removeSubscriber(list, "john.doe@example.com");

    printList(list);

    sendEmail(list, "Test Email", "This is a test email!");

    return 0;
}