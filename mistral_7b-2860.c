//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Subscriber {
    char name[50];
    char email[100];
    bool isSubscribed;
    struct Subscriber *next;
} Subscriber;

Subscriber *head = NULL;

void addSubscriber(Subscriber *subscriber) {
    if (head == NULL) {
        head = subscriber;
    } else {
        Subscriber *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = subscriber;
    }
}

void removeSubscriber(char *email) {
    Subscriber *current = head;
    Subscriber *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    printf("Email not found!\n");
}

void printList() {
    Subscriber *current = head;
    printf("Subscribers:\n");
    while (current != NULL) {
        printf("%s (%s)\n", current->name, current->email);
        current = current->next;
    }
}

int main() {
    Subscriber subscriber1 = {"Tim", "tim@example.com", true};
    Subscriber subscriber2 = {"Susan", "susan@example.com", true};
    Subscriber subscriber3 = {"Bob", "bob@example.com", false};

    addSubscriber(&subscriber1);
    addSubscriber(&subscriber2);
    addSubscriber(&subscriber3);

    printList();

    printf("\nRemoving Susan...\n");
    removeSubscriber("susan@example.com");

    printList();

    printf("\nAdding Tim again...\n");
    Subscriber subscriber4 = {"Tim", "tim@example.com", true};
    addSubscriber(&subscriber4);

    printList();

    return 0;
}

// Who needs a serious mailing list manager when you can have this hilarious one instead!