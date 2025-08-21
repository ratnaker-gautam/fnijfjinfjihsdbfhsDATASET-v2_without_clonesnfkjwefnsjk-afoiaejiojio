//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

// Define a structure to hold subscriber information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Function to add a new subscriber to the list
void addSubscriber(Subscriber *list, int *numSubscribers) {
    printf("Enter your name: ");
    scanf("%s", list[*numSubscribers].name);
    printf("Enter your email: ");
    scanf("%s", list[*numSubscribers].email);

    (*numSubscribers)++;
}

// Function to remove a subscriber from the list
void removeSubscriber(Subscriber *list, int *numSubscribers) {
    printf("Enter the name of the subscriber to remove: ");
    char name[MAX_NAME_LENGTH];
    scanf("%s", name);

    int i;
    for (i = 0; i < *numSubscribers; i++) {
        if (strcmp(list[i].name, name) == 0) {
            // Remove the subscriber from the list
            memmove(&list[i], &list[i+1], (*numSubscribers - i - 1) * sizeof(Subscriber));
            (*numSubscribers)--;
            break;
        }
    }
}

// Function to send a message to all subscribers
void sendMessage(Subscriber *list, int numSubscribers) {
    printf("Enter your message: ");
    char message[1000];
    scanf("%s", message);

    printf("Sending message to %d subscribers...\n", numSubscribers);
    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("Sending message to %s (%s)...\n", list[i].name, list[i].email);
    }
}

// Function to print the list of subscribers
void printSubscriberList(Subscriber *list, int numSubscribers) {
    printf("Subscriber list:\n");
    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("%s (%s)\n", list[i].name, list[i].email);
    }
}

int main() {
    Subscriber list[1000];
    int numSubscribers = 0;

    // Initialize the list with a sample subscriber
    strcpy(list[0].name, "John Doe");
    strcpy(list[0].email, "johndoe@example.com");
    numSubscribers = 1;

    // Main menu loop
    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Remove subscriber\n");
        printf("3. Send message\n");
        printf("4. Print subscriber list\n");
        printf("5. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSubscriber(list, &numSubscribers);
                break;
            case 2:
                removeSubscriber(list, &numSubscribers);
                break;
            case 3:
                sendMessage(list, numSubscribers);
                break;
            case 4:
                printSubscriberList(list, numSubscribers);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}