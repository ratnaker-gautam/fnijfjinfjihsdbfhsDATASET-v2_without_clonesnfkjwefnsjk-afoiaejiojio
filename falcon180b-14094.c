//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: maximum number of subscribers reached.\n");
        return;
    }
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].subscribed = 0;
        }
    }
}

void send_email(char* subject, char* body) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed) {
            printf("Sending email to %s...\n", subscribers[i].email);
        }
    }
}

int main() {
    char choice;
    while (1) {
        printf("Mailing List Manager\n");
        printf("A. Add subscriber\n");
        printf("B. Remove subscriber\n");
        printf("C. Send email\n");
        printf("Q. Quit\n");
        scanf("%c", &choice);
        switch (choice) {
            case 'A':
                char email[MAX_EMAIL_LENGTH];
                printf("Enter email address: ");
                scanf("%s", email);
                add_subscriber(email);
                break;
            case 'B':
                char remove_email[MAX_EMAIL_LENGTH];
                printf("Enter email address to remove: ");
                scanf("%s", remove_email);
                remove_subscriber(remove_email);
                break;
            case 'C':
                char subject[100];
                char body[1000];
                printf("Enter subject: ");
                scanf("%s", subject);
                printf("Enter body: ");
                scanf("%s", body);
                send_email(subject, body);
                break;
            case 'Q':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}