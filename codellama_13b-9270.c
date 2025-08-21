//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SUBSCRIBERS 100
#define MAX_SUBJECT_LEN 100
#define MAX_MESSAGE_LEN 500

typedef struct {
    char name[100];
    char email[100];
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} Subscriber;

void print_menu();
void add_subscriber();
void remove_subscriber();
void send_message();

int main() {
    int choice;
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers = 0;

    print_menu();
    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_subscriber(subscribers, &num_subscribers);
                break;
            case 2:
                remove_subscriber(subscribers, &num_subscribers);
                break;
            case 3:
                send_message(subscribers, num_subscribers);
                break;
            case 4:
                printf("Bye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
    return 0;
}

void print_menu() {
    printf("Mailing list manager\n");
    printf("-------------------\n");
    printf("1. Add a subscriber\n");
    printf("2. Remove a subscriber\n");
    printf("3. Send a message\n");
    printf("4. Quit\n");
}

void add_subscriber(Subscriber *subscribers, int *num_subscribers) {
    printf("Enter the name of the new subscriber: ");
    scanf("%s", subscribers[*num_subscribers].name);
    printf("Enter the email address of the new subscriber: ");
    scanf("%s", subscribers[*num_subscribers].email);
    *num_subscribers += 1;
}

void remove_subscriber(Subscriber *subscribers, int *num_subscribers) {
    int index;
    printf("Enter the index of the subscriber to remove: ");
    scanf("%d", &index);
    if (index < 0 || index >= *num_subscribers) {
        printf("Invalid index.\n");
        return;
    }
    for (int i = index; i < *num_subscribers - 1; i++) {
        subscribers[i] = subscribers[i + 1];
    }
    *num_subscribers -= 1;
}

void send_message(Subscriber *subscribers, int num_subscribers) {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
    printf("Enter the subject of the message: ");
    scanf("%s", subject);
    printf("Enter the message: ");
    scanf("%s", message);
    for (int i = 0; i < num_subscribers; i++) {
        printf("Sending message to %s (%s)\n", subscribers[i].name, subscribers[i].email);
        // Send email here
    }
}