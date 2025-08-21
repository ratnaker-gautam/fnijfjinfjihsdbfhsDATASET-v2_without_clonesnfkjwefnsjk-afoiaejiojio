//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a username
#define MAX_USERNAME_LEN 50

// Define the maximum length of a list name
#define MAX_LIST_NAME_LEN 50

// Define the maximum length of a subscriber email
#define MAX_EMAIL_LEN 100

// Structure to store a subscriber
typedef struct {
    char username[MAX_USERNAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

// Structure to store a list
typedef struct {
    char name[MAX_LIST_NAME_LEN];
    Subscriber* subscribers;
    int num_subscribers;
} List;

// Function to create a new list
List* createList(char* name) {
    List* newList = malloc(sizeof(List));
    if (newList == NULL) {
        fprintf(stderr, "Failed to allocate memory for new list\n");
        return NULL;
    }
    strcpy(newList->name, name);
    newList->subscribers = NULL;
    newList->num_subscribers = 0;
    return newList;
}

// Function to add a subscriber to a list
void addSubscriber(List* list, char* username, char* email) {
    Subscriber newSubscriber;
    strcpy(newSubscriber.username, username);
    strcpy(newSubscriber.email, email);
    list->subscribers = realloc(list->subscribers, (list->num_subscribers + 1) * sizeof(Subscriber));
    if (list->subscribers == NULL) {
        fprintf(stderr, "Failed to allocate memory for new subscriber\n");
        return;
    }
    list->subscribers[list->num_subscribers] = newSubscriber;
    list->num_subscribers++;
}

// Function to remove a subscriber from a list
void removeSubscriber(List* list, char* username) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].username, username) == 0) {
            list->subscribers[i] = list->subscribers[--list->num_subscribers];
            break;
        }
    }
}

// Function to display the list of subscribers
void displaySubscribers(List* list) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("%s (%s)\n", list->subscribers[i].username, list->subscribers[i].email);
    }
}

// Main program
int main() {
    List* list = createList("General");
    addSubscriber(list, "John", "john@example.com");
    addSubscriber(list, "Jane", "jane@example.com");
    addSubscriber(list, "Bob", "bob@example.com");
    displaySubscribers(list);
    removeSubscriber(list, "Bob");
    displaySubscribers(list);
    free(list);
    return 0;
}