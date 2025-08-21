//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LEN 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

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

void send_email(char* subject, char* body) {
    printf("Sending email with subject: %s\n", subject);
    printf("Email body:\n%s\n", body);
}

void send_to_all_subscribers(char* subject, char* body) {
    printf("Sending email to all subscribers...\n");
    for (int i = 0; i < num_subscribers; i++) {
        send_email(subject, body);
    }
}

void main() {
    int choice;

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Send email to all subscribers\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_subscriber();
                break;
            case 2:
                char subject[MAX_EMAIL_LEN];
                char body[MAX_EMAIL_LEN];

                printf("Enter email subject: ");
                scanf("%s", subject);

                printf("Enter email body: ");
                scanf("%s", body);

                send_to_all_subscribers(subject, body);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);
}