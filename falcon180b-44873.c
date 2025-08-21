//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    char email[MAX_SIZE];
} subscriber;

subscriber *subscribers;
int num_subscribers;

void initialize() {
    subscribers = (subscriber*)malloc(MAX_SIZE*sizeof(subscriber));
    num_subscribers = 0;
}

void add_subscriber(char *name, char *email) {
    if (num_subscribers >= MAX_SIZE) {
        printf("Error: List is full.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void remove_subscriber(char *email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            strcpy(subscribers[i].name, "");
            strcpy(subscribers[i].email, "");
            num_subscribers--;
            break;
        }
    }
}

void display_subscribers() {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Name: %s\nEmail: %s\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    initialize();

    int choice;
    do {
        printf("\nMailing List Manager\n");
        printf("1. Add Subscriber\n");
        printf("2. Remove Subscriber\n");
        printf("3. Display Subscribers\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[MAX_SIZE];
                char email[MAX_SIZE];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_subscriber(name, email);
                break;
            case 2:
                char email_to_remove[MAX_SIZE];
                printf("Enter email to remove: ");
                scanf("%s", email_to_remove);
                remove_subscriber(email_to_remove);
                break;
            case 3:
                display_subscribers();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    free(subscribers);
    return 0;
}