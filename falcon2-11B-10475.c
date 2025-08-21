//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAILS 50

typedef struct {
    char name[50];
    char emails[MAX_EMAILS][50];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];

void addSubscriber(char* name, char* email) {
    int index = -1;

    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (subscribers[i].name[0] == '\0') {
            subscribers[i].name[0] = '\0';
            subscribers[i].emails[0][0] = '\0';
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Mailing list is full. Cannot add more subscribers.\n");
        return;
    }

    strcpy(subscribers[index].name, name);
    strcpy(subscribers[index].emails[0], email);
}

void deleteSubscriber(char* name) {
    int index = -1;

    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (subscribers[i].name[0] == '\0') {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Subscriber not found. Cannot delete subscriber.\n");
        return;
    }

    for (int j = 0; j < MAX_EMAILS; j++) {
        subscribers[index].emails[j][0] = '\0';
    }

    subscribers[index].name[0] = '\0';
}

void displaySubscribers() {
    int i = 0;

    printf("Mailing List:\n");
    while (subscribers[i].name[0]!= '\0') {
        printf("%s\n", subscribers[i].name);
        for (int j = 0; j < MAX_EMAILS; j++) {
            if (subscribers[i].emails[j][0]!= '\0') {
                printf(" %s", subscribers[i].emails[j]);
            }
        }
        printf("\n");
        i++;
    }
}

int main() {
    addSubscriber("John Doe", "johndoe@example.com");
    addSubscriber("Jane Smith", "janesmith@example.com");
    addSubscriber("Bob Johnson", "bobjohnson@example.com");

    displaySubscribers();

    deleteSubscriber("John Doe");

    displaySubscribers();

    return 0;
}