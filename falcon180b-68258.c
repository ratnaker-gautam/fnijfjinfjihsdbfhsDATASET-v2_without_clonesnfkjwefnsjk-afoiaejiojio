//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

void subscribe(Subscriber *subscribers, int *num_subscribers) {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];

    printf("Enter your name: ");
    scanf("%s", name);

    printf("Enter your email address: ");
    scanf("%s", email);

    strcpy(subscribers[*num_subscribers].name, name);
    strcpy(subscribers[*num_subscribers].email, email);

    (*num_subscribers)++;
}

void unsubscribe(Subscriber *subscribers, int *num_subscribers, char *email) {
    int i;

    for (i = 0; i < *num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].name[0] = '\0';
            subscribers[i].email[0] = '\0';
            (*num_subscribers)--;
            return;
        }
    }

    printf("Email address not found.\n");
}

void send_email(Subscriber *subscribers, int num_subscribers, char *subject, char *message) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].name[0]!= '\0' && subscribers[i].email[0]!= '\0') {
            printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

int main() {
    Subscriber subscribers[1000];
    int num_subscribers = 0;

    while (1) {
        int choice;

        printf("\nMailing List Manager\n");
        printf("1. Subscribe\n");
        printf("2. Unsubscribe\n");
        printf("3. Send email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            subscribe(subscribers, &num_subscribers);
            break;
        case 2:
            printf("Enter email address to unsubscribe: ");
            char email[MAX_EMAIL_LENGTH];
            scanf("%s", email);
            unsubscribe(subscribers, &num_subscribers, email);
            break;
        case 3:
            char subject[MAX_NAME_LENGTH];
            char message[1000];

            printf("Enter subject: ");
            scanf("%s", subject);

            printf("Enter message: ");
            scanf("%[^\n]", message);

            send_email(subscribers, num_subscribers, subject, message);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}