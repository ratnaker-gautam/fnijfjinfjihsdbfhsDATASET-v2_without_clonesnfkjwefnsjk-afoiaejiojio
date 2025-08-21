//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIST_SIZE 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct Subscriber {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

typedef struct Node {
    Subscriber subscriber;
    struct Node *next;
} Node;

typedef struct List {
    Node *head;
    Node *tail;
    int size;
} List;

List mailingList = {NULL, NULL, 0};

void addSubscriber(const char *name, const char *email) {
    Node *newNode = (Node *) malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Error: Could not allocate memory for new node.\n");
        return;
    }

    strncpy(newNode->subscriber.name, name, MAX_NAME_LEN);
    strncpy(newNode->subscriber.email, email, MAX_EMAIL_LEN);
    newNode->next = NULL;

    if (mailingList.size == 0) {
        mailingList.head = newNode;
        mailingList.tail = newNode;
    } else {
        mailingList.tail->next = newNode;
        mailingList.tail = newNode;
    }

    mailingList.size++;
}

void removeSubscriber(const char *email) {
    Node *currentNode = mailingList.head;
    Node *previousNode = NULL;

    while (currentNode != NULL) {
        if (strcmp(currentNode->subscriber.email, email) == 0) {
            if (previousNode == NULL) {
                mailingList.head = currentNode->next;
            } else {
                previousNode->next = currentNode->next;
            }

            free(currentNode);
            mailingList.size--;
            return;
        }

        previousNode = currentNode;
        currentNode = currentNode->next;
    }

    printf("Error: Subscriber with email %s not found.\n", email);
}

void displaySubscribers() {
    Node *currentNode = mailingList.head;

    printf("Subscribers in the mailing list:\n");

    while (currentNode != NULL) {
        printf("%s (%s)\n", currentNode->subscriber.name, currentNode->subscriber.email);
        currentNode = currentNode->next;
    }
}

int main() {
    addSubscriber("John Doe", "john.doe@example.com");
    addSubscriber("Jane Doe", "jane.doe@example.com");

    displaySubscribers();

    removeSubscriber("jane.doe@example.com");

    displaySubscribers();

    addSubscriber("Bob Smith", "bob.smith@example.com");

    displaySubscribers();

    return 0;
}