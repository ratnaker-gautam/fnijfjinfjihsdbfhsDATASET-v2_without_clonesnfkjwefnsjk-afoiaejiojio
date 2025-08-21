//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_MESSAGE_LENGTH 512

typedef struct {
    char name[MAX_SUBSCRIBERS];
    char email[MAX_SUBSCRIBERS];
} subscriber;

int num_subscribers;
subscriber *subscribers;

void init() {
    num_subscribers = 0;
    subscribers = (subscriber *) malloc(MAX_SUBSCRIBERS * sizeof(subscriber));
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        strcpy(subscribers[i].name, "");
        strcpy(subscribers[i].email, "");
    }
}

int add_subscriber() {
    printf("Enter name: ");
    scanf("%s", subscribers[num_subscribers].name);

    printf("Enter email: ");
    scanf("%s", subscribers[num_subscribers].email);

    num_subscribers++;
    return 0;
}

int send_message(char *message) {
    for (int i = 0; i < num_subscribers; i++) {
        printf("Sending message to %s (%s)\n", subscribers[i].name, subscribers[i].email);
        // TODO: send email to subscriber
    }
    return 0;
}

int main() {
    init();

    int choice;
    while (1) {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Send message\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_subscriber();
                break;
            case 2:
                char message[MAX_MESSAGE_LENGTH];
                printf("Enter message: ");
                scanf("%s", message);
                send_message(message);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}