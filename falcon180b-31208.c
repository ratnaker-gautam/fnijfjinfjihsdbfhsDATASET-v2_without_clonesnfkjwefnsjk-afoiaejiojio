//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} subscriber;

subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber() {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    printf("Enter name: ");
    scanf("%s", subscribers[num_subscribers].name);

    printf("Enter email: ");
    scanf("%s", subscribers[num_subscribers].email);

    num_subscribers++;
}

void send_email(char* subject, char* message) {
    printf("Sending email to %d subscribers...\n", num_subscribers);
    for (int i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

void main() {
    num_subscribers = 0;

    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Send email\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_subscriber();
            break;
        case 2:
            char subject[MAX_EMAIL_LENGTH];
            char message[MAX_EMAIL_LENGTH];

            printf("Enter email subject: ");
            scanf("%s", subject);

            printf("Enter email message: ");
            scanf("%s", message);

            send_email(subject, message);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }
}