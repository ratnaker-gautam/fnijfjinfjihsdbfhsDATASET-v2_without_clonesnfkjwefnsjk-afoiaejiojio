//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Subscriber {
    char name[50];
    char email[100];
    struct Subscriber *next;
} Subscriber;

typedef struct MailList {
    char listName[50];
    int subscriberCount;
    Subscriber *firstSubscriber;
    struct MailList *next;
} MailList;

void addSubscriberToList(MailList *list, Subscriber *subscriber) {
    if (list->firstSubscriber == NULL) {
        list->firstSubscriber = subscriber;
    } else {
        Subscriber *current = list->firstSubscriber;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = subscriber;
    }
    list->subscriberCount++;
}

void removeSubscriberFromList(MailList *list, char *email) {
    Subscriber *current = list->firstSubscriber;
    Subscriber *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list->firstSubscriber = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            list->subscriberCount--;
            break;
        }
        previous = current;
        current = current->next;
    }
}

void printList(MailList *list) {
    Subscriber *current = list->firstSubscriber;
    printf("Subscribers of %s:\n", list->listName);
    while (current != NULL) {
        printf("%s <%s>\n", current->name, current->email);
        current = current->next;
    }
}

int main() {
    MailList newsletter = {"Newsletter", 0, NULL, NULL};
    Subscriber john = {"John Doe", "john@example.com"};
    Subscriber jane = {"Jane Doe", "jane@example.com"};
    Subscriber jim = {"Jim Brown", "jim@example.com"};

    addSubscriberToList(&newsletter, &john);
    addSubscriberToList(&newsletter, &jane);
    addSubscriberToList(&newsletter, &jim);

    printList(&newsletter);

    removeSubscriberFromList(&newsletter, "jane@example.com");

    printList(&newsletter);

    return 0;
}