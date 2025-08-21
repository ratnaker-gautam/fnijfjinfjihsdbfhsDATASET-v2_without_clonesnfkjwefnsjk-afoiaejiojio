//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAILS 100

typedef struct {
    char name[50];
    char email[100];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber() {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    printf("Enter subscriber name: ");
    scanf("%s", subscribers[num_subscribers].name);

    printf("Enter subscriber email: ");
    scanf("%s", subscribers[num_subscribers].email);

    num_subscribers++;
}

void remove_subscriber() {
    int index;

    printf("Enter subscriber index to remove: ");
    scanf("%d", &index);

    if (index < 0 || index >= num_subscribers) {
        printf("Error: Invalid subscriber index.\n");
        return;
    }

    num_subscribers--;
    for (int i = index; i < num_subscribers; i++) {
        strcpy(subscribers[i].name, subscribers[i+1].name);
        strcpy(subscribers[i].email, subscribers[i+1].email);
    }
}

void send_email() {
    int index;

    printf("Enter subscriber index to send email: ");
    scanf("%d", &index);

    if (index < 0 || index >= num_subscribers) {
        printf("Error: Invalid subscriber index.\n");
        return;
    }

    printf("Enter email subject: ");
    scanf("%s", subscribers[index].email);

    printf("Enter email body: ");
    scanf("%s", subscribers[index].email+strlen(subscribers[index].email));
}

int main() {
    int choice;

    do {
        printf("\nMailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Remove subscriber\n");
        printf("3. Send email\n");
        printf("4. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_subscriber();
                break;
            case 2:
                remove_subscriber();
                break;
            case 3:
                send_email();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Error: Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}