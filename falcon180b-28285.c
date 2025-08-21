//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int numSubscribers = 0;

void addSubscriber() {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];

    printf("Enter name: ");
    fgets(name, MAX_EMAIL_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter email: ");
    fgets(email, MAX_EMAIL_LENGTH, stdin);
    email[strcspn(email, "\n")] = '\0';

    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);

    numSubscribers++;
}

void sendEmail(char* message) {
    int i;

    printf("Sending email to %d subscribers...\n", numSubscribers);

    for (i = 0; i < numSubscribers; i++) {
        printf("Sending to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    int choice;

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Send email\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSubscriber();
                break;
            case 2:
                char message[MAX_EMAIL_LENGTH];

                printf("Enter message: ");
                fgets(message, MAX_EMAIL_LENGTH, stdin);
                message[strcspn(message, "\n")] = '\0';

                sendEmail(message);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}